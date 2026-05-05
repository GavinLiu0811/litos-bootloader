/*
 * Minimal STM32H7xx device header for litos-bootloader.
 * Defines register structures and base addresses needed by the H743 BSP.
 */

#ifndef _STM32H7XX_H_
#define _STM32H7XX_H_

#include "core_cm7.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========== GPIO Register Structure ========== */

typedef struct {
    volatile uint32_t MODER;     /* 0x00 */
    volatile uint32_t OTYPER;    /* 0x04 */
    volatile uint32_t OSPEEDR;   /* 0x08 */
    volatile uint32_t PUPDR;     /* 0x0C */
    volatile uint32_t IDR;       /* 0x10 */
    volatile uint32_t ODR;       /* 0x14 */
    volatile uint32_t BSRR;      /* 0x18 */
    volatile uint32_t LCKR;      /* 0x1C */
    volatile uint32_t AFR[2];    /* 0x20, 0x24 */
} GPIO_TypeDef;

/* GPIO bases (H7: AHB4 bus) */
#define GPIOA_BASE      0x58020000UL
#define GPIOB_BASE      0x58020400UL
#define GPIOC_BASE      0x58020800UL
#define GPIOD_BASE      0x58020C00UL
#define GPIOE_BASE      0x58021000UL
#define GPIOF_BASE      0x58021400UL
#define GPIOG_BASE      0x58021800UL
#define GPIOH_BASE      0x58021C00UL
#define GPIOI_BASE      0x58022000UL

#define GPIOA           ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB           ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC           ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD           ((GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE           ((GPIO_TypeDef *)GPIOE_BASE)
#define GPIOF           ((GPIO_TypeDef *)GPIOF_BASE)
#define GPIOG           ((GPIO_TypeDef *)GPIOG_BASE)
#define GPIOH           ((GPIO_TypeDef *)GPIOH_BASE)
#define GPIOI           ((GPIO_TypeDef *)GPIOI_BASE)

/* GPIO pin definitions */
#define GPIO_PIN_0      ((uint16_t)0x0001)
#define GPIO_PIN_1      ((uint16_t)0x0002)
#define GPIO_PIN_2      ((uint16_t)0x0004)
#define GPIO_PIN_3      ((uint16_t)0x0008)
#define GPIO_PIN_4      ((uint16_t)0x0010)
#define GPIO_PIN_5      ((uint16_t)0x0020)
#define GPIO_PIN_6      ((uint16_t)0x0040)
#define GPIO_PIN_7      ((uint16_t)0x0080)
#define GPIO_PIN_8      ((uint16_t)0x0100)
#define GPIO_PIN_9      ((uint16_t)0x0200)
#define GPIO_PIN_10     ((uint16_t)0x0400)
#define GPIO_PIN_11     ((uint16_t)0x0800)
#define GPIO_PIN_12     ((uint16_t)0x1000)
#define GPIO_PIN_13     ((uint16_t)0x2000)
#define GPIO_PIN_14     ((uint16_t)0x4000)
#define GPIO_PIN_15     ((uint16_t)0x8000)

/* GPIO modes (MODER register field values, not to be confused with device_types.h enums) */
#define GPIO_MODER_INPUT        0x00
#define GPIO_MODER_OUTPUT       0x01
#define GPIO_MODER_ALTERNATE    0x02
#define GPIO_MODER_ANALOG       0x03

/* GPIO output types */
#define GPIO_OTYPE_PP           0x00
#define GPIO_OTYPE_OD           0x01

/* GPIO speeds */
#define GPIO_SPEED_LOW          0x00
#define GPIO_SPEED_MEDIUM       0x01
#define GPIO_SPEED_HIGH         0x02
#define GPIO_SPEED_VERY_HIGH    0x03

/* GPIO pull */
#define GPIO_PULL_NONE          0x00
#define GPIO_PULL_UP            0x01
#define GPIO_PULL_DOWN          0x02

/* GPIO alternate functions */
#define GPIO_AF1     0x01
#define GPIO_AF2     0x02
#define GPIO_AF3     0x03
#define GPIO_AF4     0x04
#define GPIO_AF5     0x05
#define GPIO_AF6     0x06
#define GPIO_AF7     0x07
#define GPIO_AF8     0x08
#define GPIO_AF9     0x09
#define GPIO_AF10    0x0A
#define GPIO_AF11    0x0B
#define GPIO_AF12    0x0C
#define GPIO_AF13    0x0D
#define GPIO_AF14    0x0E
#define GPIO_AF15    0x0F

/* ========== USART Register Structure ========== */

typedef struct {
    volatile uint32_t CR1;       /* 0x00 */
    volatile uint32_t CR2;       /* 0x04 */
    volatile uint32_t CR3;       /* 0x08 */
    volatile uint32_t BRR;       /* 0x0C */
    volatile uint32_t GTPR;      /* 0x10 */
    volatile uint32_t RTOR;      /* 0x14 */
    volatile uint32_t RQR;       /* 0x18 */
    volatile uint32_t ISR;       /* 0x1C */
    volatile uint32_t ICR;       /* 0x20 */
    volatile uint32_t RDR;       /* 0x24 */
    volatile uint32_t TDR;       /* 0x28 */
    volatile uint32_t PRESC;     /* 0x2C */
} USART_TypeDef;

/* USART base addresses (H7) */
#define USART1_BASE     0x40011000UL
#define USART2_BASE     0x40004400UL
#define USART3_BASE     0x40004800UL
#define UART4_BASE      0x40004C00UL
#define UART5_BASE      0x40005000UL
#define USART6_BASE     0x40011400UL
#define UART7_BASE      0x40007800UL
#define UART8_BASE      0x40007C00UL

#define USART1          ((USART_TypeDef *)USART1_BASE)
#define USART2          ((USART_TypeDef *)USART2_BASE)
#define USART3          ((USART_TypeDef *)USART3_BASE)
#define UART4           ((USART_TypeDef *)UART4_BASE)
#define UART5           ((USART_TypeDef *)UART5_BASE)
#define USART6          ((USART_TypeDef *)USART6_BASE)
#define UART7           ((USART_TypeDef *)UART7_BASE)
#define UART8           ((USART_TypeDef *)UART8_BASE)

/* USART ISR bits */
#define USART_ISR_PE        (1 << 0)
#define USART_ISR_FE        (1 << 1)
#define USART_ISR_NE        (1 << 2)
#define USART_ISR_ORE       (1 << 3)
#define USART_ISR_IDLE      (1 << 4)
#define USART_ISR_RXNE      (1 << 5)
#define USART_ISR_TC        (1 << 6)
#define USART_ISR_TXE       (1 << 7)
#define USART_ISR_LBD       (1 << 8)
#define USART_ISR_CTS       (1 << 9)
#define USART_ISR_RTOF      (1 << 11)
#define USART_ISR_ABRE      (1 << 12)
#define USART_ISR_ABRF      (1 << 13)
#define USART_ISR_BUSY      (1 << 16)
#define USART_ISR_CMF       (1 << 17)
#define USART_ISR_SBKF      (1 << 18)
#define USART_ISR_TEACK     (1 << 21)
#define USART_ISR_REACK     (1 << 22)

/* USART CR1 bits */
#define USART_CR1_UE        (1 << 0)
#define USART_CR1_UESM      (1 << 1)
#define USART_CR1_RE        (1 << 2)
#define USART_CR1_TE        (1 << 3)
#define USART_CR1_IDLEIE    (1 << 4)
#define USART_CR1_RXNEIE    (1 << 5)
#define USART_CR1_TCIE      (1 << 6)
#define USART_CR1_TXEIE     (1 << 7)
#define USART_CR1_PEIE      (1 << 8)
#define USART_CR1_PS        (1 << 9)
#define USART_CR1_PCE       (1 << 10)
#define USART_CR1_WAKE      (1 << 11)
#define USART_CR1_M0        (1 << 12)
#define USART_CR1_MME       (1 << 13)
#define USART_CR1_CMIE      (1 << 14)
#define USART_CR1_OVER8     (1 << 15)
#define USART_CR1_DEDT_Msk  (0x1F << 16)
#define USART_CR1_DEDT_Pos  16
#define USART_CR1_DEAT_Msk  (0x1F << 21)
#define USART_CR1_RTOIE     (1 << 26)
#define USART_CR1_EOBIE     (1 << 27)
#define USART_CR1_M1        (1 << 28)

/* USART CR3 bits */
#define USART_CR3_DMAR      (1 << 6)
#define USART_CR3_DMAT      (1 << 7)

/* ========== DMA Register Structure ========== */

typedef struct {
    volatile uint32_t LISR;      /* 0x00 */
    volatile uint32_t HISR;      /* 0x04 */
    volatile uint32_t LIFCR;     /* 0x08 */
    volatile uint32_t HIFCR;     /* 0x0C */
    volatile uint32_t S0CR;      /* 0x10 */
    volatile uint32_t S0NDTR;    /* 0x14 */
    volatile uint32_t S0PAR;     /* 0x18 */
    volatile uint32_t S0M0AR;    /* 0x1C */
    volatile uint32_t S0M1AR;    /* 0x20 */
    volatile uint32_t S0FCR;     /* 0x24 */
} DMA_TypeDef;

/* Stream offsets from S0CR base */
#define DMA_SxCR(x)      (0x10 + (x) * 0x18)   /* S0CR=0x10, S1CR=0x28, ... */
#define DMA_SxNDTR(x)    (0x14 + (x) * 0x18)
#define DMA_SxPAR(x)     (0x18 + (x) * 0x18)
#define DMA_SxM0AR(x)    (0x1C + (x) * 0x18)
#define DMA_SxM1AR(x)    (0x20 + (x) * 0x18)
#define DMA_SxFCR(x)     (0x24 + (x) * 0x18)

/* Helper to access per-stream registers */
#define DMA_STRM_REG(dma, idx, reg_offset) \
    *((volatile uint32_t *)((uint32_t)(dma) + (reg_offset)))

/* DMA bases (H7) */
#define DMA1_BASE       0x58024000UL
#define DMA2_BASE       0x58024800UL

#define DMA1            ((DMA_TypeDef *)DMA1_BASE)
#define DMA2            ((DMA_TypeDef *)DMA2_BASE)

/* DMA stream numbers */
#define DMA_STREAM_0     0
#define DMA_STREAM_1     1
#define DMA_STREAM_2     2
#define DMA_STREAM_3     3
#define DMA_STREAM_4     4
#define DMA_STREAM_5     5
#define DMA_STREAM_6     6
#define DMA_STREAM_7     7

/* DMA SxCR bits */
#define DMA_SxCR_EN         (1 << 0)
#define DMA_SxCR_DMEIE      (1 << 1)
#define DMA_SxCR_TEIE       (1 << 2)
#define DMA_SxCR_HTIE       (1 << 3)
#define DMA_SxCR_TCIE       (1 << 4)
#define DMA_SxCR_PFCTRL     (1 << 5)
#define DMA_SxCR_DIR_Pos    6
#define DMA_SxCR_DIR_Msk    (3 << 6)
#define DMA_SxCR_CIRC       (1 << 8)
#define DMA_SxCR_PINC       (1 << 9)
#define DMA_SxCR_MINC       (1 << 10)
#define DMA_SxCR_PSIZE_Pos  11
#define DMA_SxCR_PSIZE_Msk  (3 << 11)
#define DMA_SxCR_MSIZE_Pos  13
#define DMA_SxCR_MSIZE_Msk  (3 << 13)
#define DMA_SxCR_PINCOS     (1 << 15)
#define DMA_SxCR_CT         (1 << 19)
#define DMA_SxCR_DBM        (1 << 18)
#define DMA_SxCR_PL_Pos     16
#define DMA_SxCR_PL_Msk     (3 << 16)
#define DMA_SxCR_PBURST_Pos 21
#define DMA_SxCR_MBURST_Pos 23
#define DMA_SxCR_CHSEL_Pos  25
#define DMA_SxCR_CHSEL_Msk  (7 << 25)

/* DMA FIFO status */
#define DMA_SxFCR_FTH_Pos   0
#define DMA_SxFCR_DMDIS     (1 << 2)
#define DMA_SxFCR_FS_Pos    3
#define DMA_SxFCR_FS_Msk    (7 << 3)
#define DMA_SxFCR_FEIE      (1 << 7)

/* DMA stream flag positions (low) */
#define DMA_FLAG_TC(s)  (1 << ((s) % 4 * 6 + 5))
#define DMA_FLAG_HT(s)  (1 << ((s) % 4 * 6 + 4))
#define DMA_FLAG_TE(s)  (1 << ((s) % 4 * 6 + 3))
#define DMA_FLAG_DME(s) (1 << ((s) % 4 * 6 + 2))
#define DMA_FLAG_FE(s)  (1 << ((s) % 4 * 6 + 0))
#define DMA_IS_LOW(s)   ((s) < 4)

/* ========== FLASH Register Structure ========== */

typedef struct {
    volatile uint32_t ACR;       /* 0x00 */
    volatile uint32_t ACR2;      /* 0x04 */
    volatile uint32_t KEYR1;     /* 0x08 */
    volatile uint32_t OPTKEYR1;  /* 0x0C */
    volatile uint32_t SR1;       /* 0x10 */
    volatile uint32_t CR1;       /* 0x14 */
    volatile uint32_t CCR1;      /* 0x18 */
    volatile uint32_t OPTSR_CUR; /* 0x1C */
    volatile uint32_t OPTSR_PRG; /* 0x20 */
} FLASH_TypeDef;

#define FLASH_BASE      0x52002000UL
#define FLASH           ((FLASH_TypeDef *)FLASH_BASE)

/* FLASH ACR bits */
#define FLASH_ACR_LATENCY_Msk   (0x0F << 0)
#define FLASH_ACR_PRFTEN        (1 << 8)
#define FLASH_ACR_ICEN          (1 << 9)
#define FLASH_ACR_DCEN          (1 << 10)
#define FLASH_ACR_WRHIGHFREQ    (1 << 15)

/* FLASH SR1 bits */
#define FLASH_SR1_EOP       (1 << 0)
#define FLASH_SR1_OPERR     (1 << 1)
#define FLASH_SR1_PROGERR   (1 << 3)
#define FLASH_SR1_WRPERR    (1 << 5)
#define FLASH_SR1_PGAERR    (1 << 7)
#define FLASH_SR1_STRBERR   (1 << 8)
#define FLASH_SR1_BSY       (1 << 16)
#define FLASH_SR1_CRCEND    (1 << 17)

/* FLASH CR1 bits */
#define FLASH_CR1_PG        (1 << 0)
#define FLASH_CR1_SER       (1 << 1)
#define FLASH_CR1_MER1      (1 << 2)
#define FLASH_CR1_SNB_Pos   3
#define FLASH_CR1_SNB_Msk   (0x0F << 3)
#define FLASH_CR1_PSIZE_Pos 8
#define FLASH_CR1_PSIZE_Msk (3 << 8)
#define FLASH_CR1_START     (1 << 16)
#define FLASH_CR1_LOCK      (1 << 31)

/* FLASH keys */
#define FLASH_KEY1      ((uint32_t)0x45670123)
#define FLASH_KEY2      ((uint32_t)0xCDEF89AB)

/* ========== RCC Base (H7) ========== */

#define RCC_BASE        0x58024400UL

/* RCC register offsets */
#define RCC_CR          0x00
#define RCC_CFGR        0x04
#define RCC_D1CFGR      0x08
#define RCC_D2CFGR      0x0C
#define RCC_D3CFGR      0x10
#define RCC_PLLCKSELR   0x1C
#define RCC_PLLCFGR     0x20
#define RCC_PLL1DIVR    0x24
#define RCC_AHB4ENR     0xE0
#define RCC_AHB1ENR     0x30
#define RCC_AHB2ENR     0x34
#define RCC_AHB3ENR     0x38
#define RCC_APB1LENR    0x3C  /* Low-speed APB1 */
#define RCC_APB1HENR    0x40  /* High-speed APB1 */
#define RCC_APB2ENR     0x44
#define RCC_APB3ENR     0x48
#define RCC_AHB4LPENR   0x130
#define RCC_AHB1LPENR   0xA0
#define RCC_APB1LLPENR  0xAC
#define RCC_APB2LPENR   0xB0

#define RCC_REG(offset) (*(volatile uint32_t *)(RCC_BASE + (offset)))

/* RCC AHB4ENR bits */
#define RCC_AHB4ENR_GPIOA  (1 << 0)
#define RCC_AHB4ENR_GPIOB  (1 << 1)
#define RCC_AHB4ENR_GPIOC  (1 << 2)
#define RCC_AHB4ENR_GPIOD  (1 << 3)
#define RCC_AHB4ENR_GPIOE  (1 << 4)
#define RCC_AHB4ENR_GPIOF  (1 << 5)
#define RCC_AHB4ENR_GPIOG  (1 << 6)
#define RCC_AHB4ENR_GPIOH  (1 << 7)

/* RCC APB1LENR bits */
#define RCC_APB1LENR_USART2  (1 << 17)
#define RCC_APB1LENR_USART3  (1 << 18)
#define RCC_APB1LENR_UART4   (1 << 19)
#define RCC_APB1LENR_UART5   (1 << 20)
#define RCC_APB1LENR_UART7   (1 << 39)
#define RCC_APB1LENR_UART8   (1 << 40)

/* RCC APB1HENR bits */
#define RCC_APB1HENR_FDCAN  (1 << 0)

/* RCC APB2ENR bits */
#define RCC_APB2ENR_USART1  (1 << 4)
#define RCC_APB2ENR_USART6  (1 << 5)
#define RCC_APB2ENR_SPI1    (1 << 12)
#define RCC_APB2ENR_SPI2    (1 << 13)
#define RCC_APB2ENR_SPI3    (1 << 31)
#define RCC_APB2ENR_TIM1    (1 << 0)
#define RCC_APB2ENR_HRTIM1  (1 << 28)

/* RCC AHB1ENR bits */
#define RCC_AHB1ENR_DMA1    (1 << 0)
#define RCC_AHB1ENR_DMA2    (1 << 1)

/* RCC AHB3ENR bits */
#define RCC_AHB3ENR_FMC     (1 << 0)

/* HSI and HSE values */
#ifndef HSI_VALUE
#define HSI_VALUE       64000000UL
#endif
#ifndef HSE_VALUE
#define HSE_VALUE       8000000UL
#endif
#ifndef LSI_VALUE
#define LSI_VALUE       32000UL
#endif
#ifndef LSE_VALUE
#define LSE_VALUE       32768UL
#endif

/* ========== IWDG ========== */
#define IWDG_BASE       0x58005000UL
#define IWDG_KR          (*(volatile uint32_t *)(IWDG_BASE + 0x00))
#define IWDG_PR          (*(volatile uint32_t *)(IWDG_BASE + 0x04))
#define IWDG_RLR         (*(volatile uint32_t *)(IWDG_BASE + 0x08))
#define IWDG_SR          (*(volatile uint32_t *)(IWDG_BASE + 0x0C))
#define IWDG_KR_KEY_RELOAD   0xAAAA
#define IWDG_KR_KEY_ENABLE   0xCCCC
#define IWDG_KR_KEY_ACCESS   0x5555

/* ========== WWDG ========== */
#define WWDG_BASE       0x50000000UL
#define WWDG_CR          (*(volatile uint32_t *)(WWDG_BASE + 0x00))
#define WWDG_CFR         (*(volatile uint32_t *)(WWDG_BASE + 0x04))
#define WWDG_SR          (*(volatile uint32_t *)(WWDG_BASE + 0x08))

/* ========== Helper macros ========== */

/* Clear/set bits */
#define LL_CLEAR_BITS(reg, mask)    ((reg) &= ~(mask))
#define LL_SET_BITS(reg, mask)      ((reg) |= (mask))

#ifdef __cplusplus
}
#endif

#endif /* _STM32H7XX_H_ */
