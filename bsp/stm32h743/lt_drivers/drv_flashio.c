/*
 * drv_flashio.c - Flash driver for STM32H743
 * Implements the litos device abstraction for internal flash.
 */

#include "device.h"
#include "device_types.h"
#include "stm32h7xx.h"

/* ========== Flash Register Helpers ========== */

static void flash_unlock(void)
{
    if (FLASH->CR1 & FLASH_CR1_LOCK) {
        FLASH->KEYR1 = FLASH_KEY1;
        FLASH->KEYR1 = FLASH_KEY2;
    }
}

static void flash_lock(void)
{
    FLASH->CR1 |= FLASH_CR1_LOCK;
}

static void flash_clear_status(void)
{
    FLASH->SR1 = FLASH_SR1_EOP | FLASH_SR1_OPERR | FLASH_SR1_PROGERR
                | FLASH_SR1_WRPERR | FLASH_SR1_PGAERR | FLASH_SR1_STRBERR;
}

static int flash_wait_busy(void)
{
    while (FLASH->SR1 & FLASH_SR1_BSY);
    if (FLASH->SR1 & (FLASH_SR1_PROGERR | FLASH_SR1_WRPERR | FLASH_SR1_PGAERR | FLASH_SR1_OPERR)) {
        return -1;  /* programming error */
    }
    return 0;
}

/*
 * H743 flash layout: 16 sectors of 128KB each (single-bank mode)
 * Sector 0: 0x08000000, 128KB
 * Sector 1: 0x08020000, 128KB
 * ...
 * Sector 15: 0x081E0000, 128KB
 */
#define H743_SECTOR_SIZE       (128 * 1024)
#define H743_SECTOR_NUM        16
#define H743_FLASH_START       0x08000000

static struct flash_sector_s h743_sectors[H743_SECTOR_NUM];
static struct flash_describer_s h743_desc;

/* Initialize the sector table */
static void h743_init_sectors(void)
{
    h743_desc.sector_num = H743_SECTOR_NUM;
    h743_desc.sectors = h743_sectors;
    for (int i = 0; i < H743_SECTOR_NUM; i++) {
        h743_sectors[i].addr = H743_FLASH_START + (i * H743_SECTOR_SIZE);
        h743_sectors[i].size = H743_SECTOR_SIZE;
    }
}

/* ========== Flash Operations ========== */

static int flash_erase_sector_by_addr(uint32_t addr)
{
    int sector = -1;

    /* Map address to sector number */
    for (int i = 0; i < H743_SECTOR_NUM; i++) {
        if (addr >= h743_sectors[i].addr &&
            addr < (h743_sectors[i].addr + h743_sectors[i].size)) {
            sector = i;
            break;
        }
    }
    if (sector < 0) return -1;

    flash_clear_status();
    flash_unlock();

    /* Configure for 32-bit programming size */
    FLASH->CR1 &= ~FLASH_CR1_PSIZE_Msk;
    FLASH->CR1 |= (2 << FLASH_CR1_PSIZE_Pos);  /* PSIZE = word (32-bit) */

    /* Sector erase */
    FLASH->CR1 &= ~FLASH_CR1_SNB_Msk;
    FLASH->CR1 |= ((sector << FLASH_CR1_SNB_Pos) & FLASH_CR1_SNB_Msk);
    FLASH->CR1 |= FLASH_CR1_SER;
    FLASH->CR1 |= FLASH_CR1_START;

    int ret = flash_wait_busy();

    FLASH->CR1 &= ~FLASH_CR1_SER;
    FLASH->CR1 &= ~FLASH_CR1_SNB_Msk;

    flash_lock();
    return ret;
}

static int flash_program_word(uint32_t addr, uint32_t data)
{
    if (addr & 0x03) return -1;  /* alignment check */

    flash_clear_status();
    flash_unlock();

    /* Wait for previous operation */
    if (flash_wait_busy() < 0) {
        flash_lock();
        return -1;
    }

    /* Configure for 32-bit programming */
    FLASH->CR1 &= ~FLASH_CR1_PSIZE_Msk;
    FLASH->CR1 |= (2 << FLASH_CR1_PSIZE_Pos);  /* word */
    FLASH->CR1 |= FLASH_CR1_PG;

    /* Write the word */
    *(__IO uint32_t *)addr = data;
    __DSB();

    int ret = flash_wait_busy();

    FLASH->CR1 &= ~FLASH_CR1_PG;
    flash_lock();
    return ret;
}

/* ========== Device Driver Interface ========== */

static int32_t flash_init(struct lt_dev_s *dev)
{
    h743_init_sectors();
    return 0;
}

static int32_t flash_open(struct lt_dev_s *dev, uint16_t flag)
{
    flash_unlock();
    return 0;
}

static int32_t flash_close(struct lt_dev_s *dev)
{
    flash_lock();
    return 0;
}

static int32_t flash_read(struct lt_dev_s *dev, void *buffer, int32_t size, int32_t pos)
{
    uint32_t addr = (uint32_t)pos;
    uint32_t *data = (uint32_t *)buffer;
    int32_t read_len = (size + 3) & ~3;
    int32_t count = 0;

    if (addr < H743_FLASH_START) return -1;
    if (addr + size > H743_FLASH_START + H743_SECTOR_NUM * H743_SECTOR_SIZE) return -1;

    for (int i = 0; i < read_len; i += 4) {
        *data++ = *((volatile uint32_t *)(addr + i));
        count += 4;
    }

    return count;
}

static int32_t flash_write(struct lt_dev_s *dev, const void *buffer, int32_t size, int32_t pos)
{
    uint32_t addr = (uint32_t)pos;
    const uint32_t *data = (const uint32_t *)buffer;

    for (int i = 0; i < size; i += 4) {
        if (flash_program_word(addr + i, *data++) < 0) return -1;
    }
    return size;
}

static int32_t flash_ioctl(struct lt_dev_s *dev, uint32_t cmd, void *arg)
{
    int ret = 0;

    switch (cmd) {
        case FLASH_CTRL_LOCK:
            flash_lock();
            break;

        case FLASH_CTRL_UNLOCK:
            flash_unlock();
            break;

        case FLASH_CTRL_ERASE_SECTOR: {
            struct flash_sector_s *sector = (struct flash_sector_s *)arg;
            if (sector) {
                ret = flash_erase_sector_by_addr(sector->addr);
            } else {
                ret = -1;
            }
            break;
        }

        case FLASH_CTRL_ERASE_ALL:
            flash_unlock();
            for (int i = 1; i < H743_SECTOR_NUM; i++) {
                ret = flash_erase_sector_by_addr(h743_sectors[i].addr);
                if (ret < 0) break;
            }
            break;

        case FLASH_CTRL_PROGRAM_WORD: {
            struct flash_program_s *prog = (struct flash_program_s *)arg;
            if (prog) {
                ret = flash_program_word(prog->addr, prog->data);
            } else {
                ret = -1;
            }
            break;
        }

        case FLASH_CTRL_GET_DESC: {
            struct flash_describer_s *out = (struct flash_describer_s *)arg;
            if (out) {
                *out = h743_desc;
                ret = 0;
            } else {
                ret = -1;
            }
            break;
        }

        default:
            ret = -1;
            break;
    }

    return ret;
}

static struct lt_dev_s flash_dev;

int32_t flash_dev_register(void)
{
    flash_dev.init   = flash_init;
    flash_dev.open   = flash_open;
    flash_dev.close  = flash_close;
    flash_dev.read   = flash_read;
    flash_dev.write  = flash_write;
    flash_dev.ioctl  = flash_ioctl;
    flash_dev.priv_data = &h743_desc;

    return lt_dev_register(&flash_dev, "flash", O_RDWR);
}
