/*
 * Minimal CMSIS-core compatible header for Cortex-M7.
 * Provides essential types, intrinsics, and register base definitions
 * needed by the litos-bootloader for STM32H743.
 */

#ifndef _CORE_CM7_H_
#define _CORE_CM7_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========== Compiler / Intrinsics ========== */

#define __ASM            __asm
#define __INLINE         inline
#define __STATIC_INLINE  static inline
#define __I              volatile const
#define __O              volatile
#define __IO             volatile

__STATIC_INLINE void __enable_irq(void)  { __ASM volatile("cpsie i"); }
__STATIC_INLINE void __disable_irq(void) { __ASM volatile("cpsid i"); }
__STATIC_INLINE uint32_t __get_MSP(void) { uint32_t r; __ASM volatile("mrs %0,msp" : "=r"(r)); return r; }
__STATIC_INLINE void __set_MSP(uint32_t sp) { __ASM volatile("msr msp,%0" : : "r"(sp)); }
__STATIC_INLINE uint32_t __get_PRIMASK(void) { uint32_t r; __ASM volatile("mrs %0,primask" : "=r"(r)); return r; }
__STATIC_INLINE void __set_PRIMASK(uint32_t v) { __ASM volatile("msr primask,%0" : : "r"(v)); }

/* ========== NVIC Registers ========== */

#define NVIC_BASE       0xE000E100UL
#define NVIC_ISER        ((volatile uint32_t *)(NVIC_BASE + 0x000))
#define NVIC_ICER        ((volatile uint32_t *)(NVIC_BASE + 0x080))
#define NVIC_ISPR        ((volatile uint32_t *)(NVIC_BASE + 0x100))
#define NVIC_ICPR        ((volatile uint32_t *)(NVIC_BASE + 0x180))
#define NVIC_IPR         ((volatile uint8_t  *)(NVIC_BASE + 0x300))

__STATIC_INLINE void NVIC_EnableIRQ(int irqn)
{
    if (irqn >= 0) NVIC_ISER[(uint32_t)irqn >> 5] = (1UL << ((uint32_t)irqn & 0x1F));
}

__STATIC_INLINE void NVIC_DisableIRQ(int irqn)
{
    if (irqn >= 0) NVIC_ICER[(uint32_t)irqn >> 5] = (1UL << ((uint32_t)irqn & 0x1F));
}

__STATIC_INLINE void NVIC_SetPriority(int irqn, uint32_t priority)
{
    if (irqn >= 0) NVIC_IPR[(uint32_t)irqn] = (uint8_t)(priority & 0xFF);
    else {
        /* System handler priority - use SHPRx */
        volatile uint32_t *shp = (volatile uint32_t *)0xE000ED18UL;
        uint32_t idx = ((uint32_t)(-irqn) - 4) >> 2;
        uint32_t shift = (((uint32_t)(-irqn) - 4) & 3) * 8;
        shp[idx] = (shp[idx] & ~(0xFFUL << shift)) | ((priority & 0xFF) << shift);
    }
}

__STATIC_INLINE uint32_t NVIC_EncodePriority(uint32_t priority_group, uint32_t preempt, uint32_t sub)
{
    uint32_t pre_shift = 8 - priority_group;
    uint32_t sub_shift = priority_group;
    return ((preempt << pre_shift) | (sub << sub_shift)) & 0xFF;
}

__STATIC_INLINE uint32_t NVIC_GetPriorityGrouping(void)
{
    volatile uint32_t *aircr = (volatile uint32_t *)0xE000ED0CUL;
    uint32_t prigroup = (*aircr & 0x700UL) >> 8;
    if (prigroup > 7) prigroup = 7;
    return (7 - prigroup);
}

/* Memory barrier intrinsics — must come before their first use */
__STATIC_INLINE void __DSB(void) { __ASM volatile("dsb"); }
__STATIC_INLINE void __DMB(void) { __ASM volatile("dmb"); }
__STATIC_INLINE void __ISB(void) { __ASM volatile("isb"); }

__STATIC_INLINE void NVIC_SystemReset(void)
{
    __DSB();
    volatile uint32_t *aircr = (volatile uint32_t *)0xE000ED0CUL;
    *aircr = (0x5FA << 16) | (*aircr & 0x700) | (1 << 2);
    __DSB();
    while(1);
}

/* ========== System Control Block ========== */

#define SCB_BASE        0xE000ED00UL
#define SCB_VTOR         (*(volatile uint32_t *)(SCB_BASE + 0x08))
#define SCB_AIRCR        (*(volatile uint32_t *)(SCB_BASE + 0x0C))
#define SCB_SCR          (*(volatile uint32_t *)(SCB_BASE + 0x10))
#define SCB_CCR          (*(volatile uint32_t *)(SCB_BASE + 0x14))
#define SCB_SHPR         ((volatile uint32_t *)(SCB_BASE + 0x18))

/* ========== SysTick ========== */

#define SysTick_BASE     0xE000E010UL
#define SysTick_CTRL     (*(volatile uint32_t *)(SysTick_BASE + 0x00))
#define SysTick_LOAD     (*(volatile uint32_t *)(SysTick_BASE + 0x04))
#define SysTick_VAL      (*(volatile uint32_t *)(SysTick_BASE + 0x08))
#define SysTick_CALIB    (*(volatile uint32_t *)(SysTick_BASE + 0x0C))

/* SysTick_IRQn = -1 */

/* ========== Interrupt Numbers (H743-specific) ========== */

typedef enum {
    NonMaskableInt_IRQn    = -14,
    HardFault_IRQn         = -13,
    MemoryManagement_IRQn  = -12,
    BusFault_IRQn          = -11,
    UsageFault_IRQn        = -10,
    SVCall_IRQn            = -5,
    DebugMonitor_IRQn      = -4,
    PendSV_IRQn            = -2,
    SysTick_IRQn           = -1,

    WWDG_IRQn              = 0,      /* Window WatchDog */
    PVD_AVD_IRQn           = 1,
    TAMP_STAMP_IRQn        = 2,
    RTC_WKUP_IRQn          = 3,
    FLASH_IRQn             = 4,
    RCC_IRQn               = 5,
    EXTI0_IRQn             = 6,
    EXTI1_IRQn             = 7,
    EXTI2_IRQn             = 8,
    EXTI3_IRQn             = 9,
    EXTI4_IRQn             = 10,
    DMA1_Stream0_IRQn      = 11,
    DMA1_Stream1_IRQn      = 12,
    DMA1_Stream2_IRQn      = 13,
    DMA1_Stream3_IRQn      = 14,
    DMA1_Stream4_IRQn      = 15,
    DMA1_Stream5_IRQn      = 16,
    DMA1_Stream6_IRQn      = 17,
    ADC1_2_IRQn            = 18,
    CAN1_TX_IRQn           = 19,
    CAN1_RX0_IRQn          = 20,
    CAN1_RX1_IRQn          = 21,
    CAN1_SCE_IRQn          = 22,
    EXTI9_5_IRQn           = 23,
    TIM1_BRK_IRQn          = 24,
    TIM1_UP_IRQn           = 25,
    TIM1_TRG_COM_IRQn      = 26,
    TIM1_CC_IRQn           = 27,
    TIM2_IRQn              = 28,
    TIM3_IRQn              = 29,
    TIM4_IRQn              = 30,
    I2C1_EV_IRQn           = 31,
    I2C1_ER_IRQn           = 32,
    I2C2_EV_IRQn           = 33,
    I2C2_ER_IRQn           = 34,
    SPI1_IRQn              = 35,
    SPI2_IRQn              = 36,
    USART1_IRQn            = 37,
    USART2_IRQn            = 38,
    USART3_IRQn            = 39,
    EXTI15_10_IRQn         = 40,
    RTC_Alarm_IRQn         = 41,
    HRTIM1_MASTER_IRQn     = 46,
    TIM8_BRK_IRQn          = 47,
    TIM8_UP_IRQn           = 48,
    TIM8_TRG_COM_IRQn      = 49,
    TIM8_CC_IRQn           = 50,
    DMA1_Stream7_IRQn      = 55,
    FMC_IRQn               = 56,
    SDMMC1_IRQn            = 57,
    TIM5_IRQn              = 58,
    SPI3_IRQn              = 59,
    UART4_IRQn             = 60,
    UART5_IRQn             = 61,
    TIM6_DAC_IRQn          = 62,
    TIM7_IRQn              = 63,
    DMA2_Stream0_IRQn      = 64,
    DMA2_Stream1_IRQn      = 65,
    DMA2_Stream2_IRQn      = 66,
    DMA2_Stream3_IRQn      = 67,
    DMA2_Stream4_IRQn      = 68,
    CAN2_TX_IRQn           = 71,
    CAN2_RX0_IRQn          = 72,
    CAN2_RX1_IRQn          = 73,
    CAN2_SCE_IRQn          = 74,
    OTG_FS_IRQn            = 77,
    DMA2_Stream5_IRQn      = 78,
    DMA2_Stream6_IRQn      = 79,
    DMA2_Stream7_IRQn      = 80,
    USART6_IRQn            = 81,
    I2C3_EV_IRQn           = 82,
    I2C3_ER_IRQn           = 83,
    SAI1_IRQn              = 87,
    SDMMC2_IRQn            = 93,
    SPDIF_RX_IRQn          = 99,
    HRTIM1_FLT_IRQn        = 100,
    DFSDM1_FLT0_IRQn       = 110,
    DFSDM1_FLT1_IRQn       = 111,
    UART7_IRQn             = 115,
    UART8_IRQn             = 116,
    SWPMI1_IRQn            = 119,
    LPTIM1_IRQn            = 120,
    LPTIM2_IRQn            = 121,
    LPUART1_IRQn           = 122,
    MDIOS_IRQn             = 132,
    CRS_IRQn               = 140,
    OCTOSPI1_IRQn          = 144,
    OCTOSPI2_IRQn          = 145,
    FMAC_IRQn              = 151,
    CORDIC_IRQn            = 152,
    UART9_IRQn             = 153,
    USART10_IRQn           = 154,
} IRQn_Type;

#ifdef __cplusplus
}
#endif

#endif /* _CORE_CM7_H_ */
