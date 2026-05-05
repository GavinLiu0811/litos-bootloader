/*
 * drv_gpio.c - GPIO driver for STM32H743
 * Uses a pin-to-hardware lookup table (same pattern as F4 version).
 * Pin numbers are board-specific: adjust gpio_list[] for your board.
 */

#include "device.h"
#include "drv_gpio.h"
#include "device_types.h"

#define GPIO_NUM_MAX 16

/*
 * Pin mapping table: maps logical pin numbers to (port, pin_register, af, clock).
 * Default: PB0 = LED1, PB1 = LED2, PB2-PB15 available.
 * Adjust for your board's hardware layout.
 */
static struct stm32h7xx_gpio_s gpio_list[GPIO_NUM_MAX] = {
    {GPIO_PIN_0,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 0: PB0  - LED1 */
    {GPIO_PIN_1,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 1: PB1  - LED2 */
    {GPIO_PIN_2,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 2: PB2 */
    {GPIO_PIN_3,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 3: PB3 */
    {GPIO_PIN_4,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 4: PB4 */
    {GPIO_PIN_5,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 5: PB5 */
    {GPIO_PIN_6,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 6: PB6 */
    {GPIO_PIN_7,  GPIOB, GPIO_AF1, RCC_AHB4ENR_GPIOB},   /* 7: PB7 */
    {GPIO_PIN_0,  GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 8: PC0 */
    {GPIO_PIN_1,  GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 9: PC1 */
    {GPIO_PIN_2,  GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 10: PC2 */
    {GPIO_PIN_3,  GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 11: PC3 */
    {GPIO_PIN_4,  GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 12: PC4 */
    {GPIO_PIN_13, GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 13: PC13 */
    {GPIO_PIN_14, GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 14: PC14 */
    {GPIO_PIN_15, GPIOC, GPIO_AF1, RCC_AHB4ENR_GPIOC},   /* 15: PC15 */
};

static struct lt_dev_s h7_gpio_dev;

static int32_t gpio_init(struct lt_dev_s *dev)    { return 0; }
static int32_t gpio_open(struct lt_dev_s *dev, uint16_t flag) { return 0; }
static int32_t gpio_close(struct lt_dev_s *dev)   { return 0; }
static int32_t gpio_read(struct lt_dev_s *dev, void *buf, int32_t sz, int32_t pos) { return 0; }

static int32_t gpio_write(struct lt_dev_s *dev, const void *buffer, int32_t size, int32_t pos)
{
    struct gpio_info_s *info = (struct gpio_info_s *)buffer;
    if (!info || info->pin >= GPIO_NUM_MAX) return -1;

    struct stm32h7xx_gpio_s *g = &gpio_list[info->pin];
    if (info->status) {
        g->port->BSRR = g->pin;                 /* Set pin */
    } else {
        g->port->BSRR = (g->pin << 16);         /* Reset pin */
    }
    return sizeof(struct gpio_info_s);
}

static int32_t gpio_ioctl(struct lt_dev_s *dev, uint32_t cmd, void *args)
{
    if (cmd != LT_DEVICE_CTRL_CONFIG) return -1;

    struct gpio_info_s *info = (struct gpio_info_s *)args;
    if (!info || info->pin >= GPIO_NUM_MAX) return -1;

    struct stm32h7xx_gpio_s *g = &gpio_list[info->pin];

    /* Enable GPIO clock (H7: AHB4ENR) */
    RCC_REG(RCC_AHB4ENR) |= g->clock;

    uint32_t mode_pos;
    for (mode_pos = 0; mode_pos < 32; mode_pos += 2) {
        if ((1UL << (mode_pos / 2)) == g->pin) break;
    }

    if (info->mode == GPIO_MODER_OUTPUT) {
        g->port->MODER   = (g->port->MODER & ~(0x03UL << mode_pos)) | (GPIO_MODER_OUTPUT << mode_pos);
        g->port->OTYPER  &= ~g->pin;            /* Push-pull */
        g->port->OSPEEDR |= (0x03UL << mode_pos);  /* Very high */
        g->port->PUPDR   &= ~(0x03UL << mode_pos); /* No pull */

        if (info->status) {
            g->port->BSRR = g->pin;
        } else {
            g->port->BSRR = (g->pin << 16);
        }
    } else {
        g->port->MODER = (g->port->MODER & ~(0x03UL << mode_pos)) | (GPIO_MODER_INPUT << mode_pos);
        g->port->PUPDR &= ~(0x03UL << mode_pos);
    }

    return 0;
}

int32_t stm32h7xx_gpio_register(void)
{
    h7_gpio_dev.init  = gpio_init;
    h7_gpio_dev.open  = gpio_open;
    h7_gpio_dev.close = gpio_close;
    h7_gpio_dev.read  = gpio_read;
    h7_gpio_dev.write = gpio_write;
    h7_gpio_dev.ioctl = gpio_ioctl;

    return lt_dev_register(&h7_gpio_dev, "gpio", O_RDWR);
}
