#include "device.h"
#include "stm32f4xx.h"

#ifndef VDD_VALUE
#define VDD_VALUE 3300
#endif

struct flash_sector_s{
	unsigned int addr;
	unsigned int size;
};

struct flash_describer_s{
  unsigned int sector_num;
  struct flash_sector_s *sectors;
};

#define SECTOR_MASK                    ((uint32_t)0xFFFFFF07)

#define RDP_KEY                        ((uint16_t)0x00A5)

#define FLASH_KEY1                     ((uint32_t)0x45670123)
#define FLASH_KEY2                     ((uint32_t)0xCDEF89AB)
#define FLASH_OPT_KEY1                 ((uint32_t)0x08192A3B)
#define FLASH_OPT_KEY2                 ((uint32_t)0x4C5D6E7F)


#define FLASH_FLAG_EOP                 ((uint32_t)0x00000001)  /*!< FLASH End of Operation flag */
#define FLASH_FLAG_OPERR               ((uint32_t)0x00000002)  /*!< FLASH operation Error flag */
#define FLASH_FLAG_WRPERR              ((uint32_t)0x00000010)  /*!< FLASH Write protected error flag */
#define FLASH_FLAG_PGAERR              ((uint32_t)0x00000020)  /*!< FLASH Programming Alignment error flag */
#define FLASH_FLAG_PGPERR              ((uint32_t)0x00000040)  /*!< FLASH Programming Parallelism error flag  */
#define FLASH_FLAG_PGSERR              ((uint32_t)0x00000080)  /*!< FLASH Programming Sequence error flag  */
#define FLASH_FLAG_BSY                 ((uint32_t)0x00010000)  /*!< FLASH Busy flag */ 
#define IS_FLASH_CLEAR_FLAG(FLAG)      ((((FLAG) & (uint32_t)0xFFFFFF0C) == 0x00000000) && ((FLAG) != 0x00000000))

#define VoltageRange_1                 ((uint8_t)0x00)  /*!<Device operating range: 1.8V to 2.1V */
#define VoltageRange_2                 ((uint8_t)0x01)  /*!<Device operating range: 2.1V to 2.7V */
#define VoltageRange_3                 ((uint8_t)0x02)  /*!<Device operating range: 2.7V to 3.6V */
#define VoltageRange_4                 ((uint8_t)0x03)  /*!<Device operating range: 2.7V to 3.6V + External Vpp */


#define FLASH_PSIZE_BYTE               ((uint32_t)0x00000000)
#define FLASH_PSIZE_HALF_WORD          ((uint32_t)0x00000100)
#define FLASH_PSIZE_WORD               ((uint32_t)0x00000200)
#define FLASH_PSIZE_DOUBLE_WORD        ((uint32_t)0x00000300)
#define CR_PSIZE_MASK                  ((uint32_t)0xFFFFFCFF)

typedef enum
{ 
  FLASH_BUSY = 1,
  FLASH_ERROR_PGS,
  FLASH_ERROR_PGP,
  FLASH_ERROR_PGA,
  FLASH_ERROR_WRP,
  FLASH_ERROR_PROGRAM,
  FLASH_ERROR_OPERATION,
  FLASH_COMPLETE
}flash_status_e;


void flash_unlock(void)
{
  if((FLASH->CR & FLASH_CR_LOCK) != RESET){
    FLASH->KEYR = FLASH_KEY1;
    FLASH->KEYR = FLASH_KEY2;
  }  
}


void flash_lock(void)
{
  FLASH->CR |= FLASH_CR_LOCK;
}

void flash_delay(unsigned int x)
{
  while(x > 0){
    for(int i = 0;i < 2000;i++);
    x--;
  }
}


flash_status_e flash_get_status(void)
{
  flash_status_e flashstatus = FLASH_COMPLETE;
  
  if((FLASH->SR & FLASH_FLAG_BSY) == FLASH_FLAG_BSY) 
  {
    flashstatus = FLASH_BUSY;
  }
  else 
  {  
    if((FLASH->SR & FLASH_FLAG_WRPERR) != (uint32_t)0x00)
    { 
      flashstatus = FLASH_ERROR_WRP;
    }
    else 
    {
      if((FLASH->SR & (uint32_t)0xEF) != (uint32_t)0x00)
      {
        flashstatus = FLASH_ERROR_PROGRAM; 
      }
      else
      {
        if((FLASH->SR & FLASH_FLAG_OPERR) != (uint32_t)0x00)
        {
          flashstatus = FLASH_ERROR_OPERATION;
        }
        else
        {
          flashstatus = FLASH_COMPLETE;
        }
      }
    }
  }
  /* Return the FLASH Status */
  return flashstatus;
}

flash_status_e flash_wait(void)
{ 
  __IO flash_status_e status = FLASH_COMPLETE;
   
  /* Check for the FLASH Status */
  status = flash_get_status();

  /* Wait for the FLASH operation to complete by polling on BUSY flag to be reset.
     Even if the FLASH operation fails, the BUSY flag will be reset and an error
     flag will be set */
  while(status == FLASH_BUSY)
  {
    flash_delay(5);
    status = flash_get_status();
  }
  /* Return the operation status */
  return status;
}


int flash_get_sector(struct flash_describer_s *desc, uint32_t Address)
{
    int sector = -1;

    for(int i = 0; i < desc->sector_num; i++){
        if(Address >= desc->sectors[i].addr && Address < desc->sectors[i].addr + desc->sectors[i].size){
            sector = i;
            break;
        }
    }
    return sector;
}


flash_status_e flash_erase_sector(uint32_t FLASH_Sector, uint8_t VoltageRange)
{
  uint32_t tmp_psize = 0x0;
  flash_status_e status = FLASH_COMPLETE;

  if(VoltageRange == VoltageRange_1)
  {
     tmp_psize = FLASH_PSIZE_BYTE;
  }
  else if(VoltageRange == VoltageRange_2)
  {
    tmp_psize = FLASH_PSIZE_HALF_WORD;
  }
  else if(VoltageRange == VoltageRange_3)
  {
    tmp_psize = FLASH_PSIZE_WORD;
  }
  else
  {
    tmp_psize = FLASH_PSIZE_DOUBLE_WORD;
  }
  /* Wait for last operation to be completed */
  status = flash_wait();
  
  if(status == FLASH_COMPLETE)
  { 
    /* if the previous operation is completed, proceed to erase the sector */
    FLASH->CR &= CR_PSIZE_MASK;
    FLASH->CR |= tmp_psize;
    FLASH->CR &= SECTOR_MASK;
    FLASH->CR |= FLASH_CR_SER | (FLASH_Sector << 3);
    FLASH->CR |= FLASH_CR_STRT;
    
    /* Wait for last operation to be completed */
    status = flash_wait();
    
    /* if the erase operation is completed, disable the SER Bit */
    FLASH->CR &= (~FLASH_CR_SER);
    FLASH->CR &= SECTOR_MASK; 
  }
  /* Return the Erase Status */
  return status;
}

flash_status_e flash_program_byte(uint32_t Address, uint8_t Data)
{
  flash_status_e status = FLASH_COMPLETE;

  /* Wait for last operation to be completed */
  status = flash_wait();
  
  if(status == FLASH_COMPLETE)
  {
    /* if the previous operation is completed, proceed to program the new data */
    FLASH->CR &= CR_PSIZE_MASK;
    FLASH->CR |= FLASH_PSIZE_BYTE;
    FLASH->CR |= FLASH_CR_PG;
  
    *(__IO uint8_t*)Address = Data;
        
    /* Wait for last operation to be completed */
    status = flash_wait();

    /* if the program operation is completed, disable the PG Bit */
    FLASH->CR &= (~FLASH_CR_PG);
  } 

  /* Return the Program Status */
  return status;
}

flash_status_e flash_program_word(uint32_t Address, uint32_t Data)
{
  flash_status_e status = FLASH_COMPLETE;

  /* Wait for last operation to be completed */
  status = flash_wait();
  
  if(status == FLASH_COMPLETE)
  {
    /* if the previous operation is completed, proceed to program the new data */
    FLASH->CR &= CR_PSIZE_MASK;
    FLASH->CR |= FLASH_PSIZE_WORD;
    FLASH->CR |= FLASH_CR_PG;
  
    *(__IO uint32_t*)Address = Data;
        
    /* Wait for last operation to be completed */
    status = flash_wait();

    /* if the program operation is completed, disable the PG Bit */
    FLASH->CR &= (~FLASH_CR_PG);
  } 
  /* Return the Program Status */
  return status;
}

static int32_t flash_read(struct lt_dev_s *dev, void *buffer, int32_t buflen,int32_t pos)
{
    
  int i;
  uint32_t  addr;
  uint32_t *data;

  /* i don't know why there are always PGPERR and PGSERR when startup, clear it here */
  FLASH->SR = 0xF0;

  data = (uint32_t *)buffer;
	struct flash_sector_s *sct = (struct flash_sector_s *)dev->priv_data;
	
	addr = sct->addr + pos;
	
	for(i = 0;i < buflen ;i++){
		*data = *((volatile uint32_t *)addr);
		data++;
		addr+=4;
	}
	return buflen;
}
static int32_t  flash_init (struct lt_dev_s *dev)
{
  flash_lock();
	return 0;
}

static int32_t flash_open(struct lt_dev_s *dev,uint16_t flag)
{
  flash_lock();
	return 0;
}

static int32_t flash_write(struct lt_dev_s *dev, const void *buffer, int32_t buflen,int32_t pos)
{
	uint32_t  sector_number;
	uint32_t *data = (uint32_t *)buffer;
	uint32_t  addr;

	int i;
    
  /* i don't know why there are always PGPERR and PGSERR when startup, clear it here */
  FLASH->SR = 0xF0;
	
	struct flash_sector_s *sct = (struct flash_sector_s *)dev->priv_data;
	
	if(buflen > sct->size){
		return -1;
	}
	
	if(VDD_VALUE < 2700){
		return -1;
	}
	
	flash_unlock();
	sector_number = 12;//flash_get_sector(sct->addr);
	flash_erase_sector(sector_number,VoltageRange_3);
	
	addr = sct->addr + pos;
	for(i = 0;i < buflen;i++){
		flash_program_word(addr,*data);
		data++;
		addr+=4;
	}

	flash_lock();

	return buflen;
}

struct flash_sector_s stm32f405_sectors[12] = {
	{.addr = 0x08000000,.size = 16 * 1024,},
  {.addr = 0x08004000,.size = 16 * 1024,},
  {.addr = 0x08008000,.size = 16 * 1024,},
  {.addr = 0x0800C000,.size = 16 * 1024,},
  {.addr = 0x08010000,.size = 64 * 1024,},
  {.addr = 0x08020000,.size = 128 * 1024,},
  {.addr = 0x08040000,.size = 128 * 1024,},
  {.addr = 0x08060000,.size = 128 * 1024,},
  {.addr = 0x08080000,.size = 128 * 1024,},
  {.addr = 0x080A0000,.size = 128 * 1024,},
  {.addr = 0x080C0000,.size = 128 * 1024,},
  {.addr = 0x080E0000,.size = 128 * 1024,},
};

struct flash_describer_s stm32f405_desc = {.sector_num = 12, .sectors = stm32f405_sectors};

struct lt_dev_s flash_dev;

int32_t flash_dev_register(void)
{
	flash_dev.open = flash_open;
	flash_dev.read = flash_read;
	flash_dev.write = flash_write;
	flash_dev.priv_data = &stm32f405_desc;
	flash_dev.init  = flash_init;
	
	return lt_dev_register(&flash_dev,"flash",O_RDWR);
}
