/**
  * Startup file for STM32H743 (Cortex-M7)
  * Minimal GCC startup for litos-bootloader
  * Vector table matches STM32H743xx CMSIS definitions.
  */

.syntax unified
.cpu cortex-m7
.fpu fpv5-d16
.thumb

.global g_pfnVectors
.global Default_Handler

/* Symbols from linker script */
.word _sidata
.word _sdata
.word _edata
.word _sbss
.word _ebss

.section .text.Reset_Handler
.weak Reset_Handler
.type Reset_Handler, %function
Reset_Handler:
    ldr   sp, =_estack

/* Copy .data from flash to RAM */
    ldr r0, =_sdata
    ldr r1, =_edata
    ldr r2, =_sidata
    movs r3, #0
    b LoopCopyDataInit

CopyDataInit:
    ldr r4, [r2, r3]
    str r4, [r0, r3]
    adds r3, r3, #4

LoopCopyDataInit:
    adds r4, r0, r3
    cmp r4, r1
    bcc CopyDataInit

/* Zero fill .bss */
    ldr r2, =_sbss
    ldr r4, =_ebss
    movs r3, #0
    b LoopFillZerobss

FillZerobss:
    str r3, [r2]
    adds r2, r2, #4

LoopFillZerobss:
    cmp r2, r4
    bcc FillZerobss

/* Call SystemInit */
    bl SystemInit
/* Call constructors */
    bl __libc_init_array
/* Call main */
    bl main
    bx lr
.size Reset_Handler, .-Reset_Handler

.section .text.Default_Handler,"ax",%progbits
Default_Handler:
Infinite_Loop:
    b Infinite_Loop
.size Default_Handler, .-Default_Handler

/* Vector table */
.section .isr_vector,"a",%progbits
.type g_pfnVectors, %object
.size g_pfnVectors, .-g_pfnVectors

g_pfnVectors:
    .word _estack
    .word Reset_Handler

/* System exceptions */
    .word NMI_Handler                       /* NMI */
    .word HardFault_Handler                 /* HardFault */
    .word MemManage_Handler                 /* MemManage */
    .word BusFault_Handler                  /* BusFault */
    .word UsageFault_Handler                /* UsageFault */
    .word 0                                 /* Reserved */
    .word 0                                 /* Reserved */
    .word 0                                 /* Reserved */
    .word 0                                 /* Reserved */
    .word SVC_Handler                       /* SVCall */
    .word DebugMon_Handler                  /* DebugMon */
    .word 0                                 /* Reserved */
    .word PendSV_Handler                    /* PendSV */
    .word SysTick_Handler                   /* SysTick */

/* External interrupts (STM32H743) */
    .word WWDG_IRQHandler                   /* 0:  WWDG */
    .word PVD_AVD_IRQHandler                /* 1:  PVD/AVD */
    .word TAMP_STAMP_IRQHandler             /* 2:  Tamper/TimeStamp */
    .word RTC_WKUP_IRQHandler               /* 3:  RTC Wakeup */
    .word FLASH_IRQHandler                  /* 4:  FLASH */
    .word RCC_IRQHandler                    /* 5:  RCC */
    .word EXTI0_IRQHandler                  /* 6:  EXTI Line0 */
    .word EXTI1_IRQHandler                  /* 7:  EXTI Line1 */
    .word EXTI2_IRQHandler                  /* 8:  EXTI Line2 */
    .word EXTI3_IRQHandler                  /* 9:  EXTI Line3 */
    .word EXTI4_IRQHandler                  /* 10: EXTI Line4 */
    .word DMA1_Stream0_IRQHandler           /* 11: DMA1 Stream0 */
    .word DMA1_Stream1_IRQHandler           /* 12: DMA1 Stream1 */
    .word DMA1_Stream2_IRQHandler           /* 13: DMA1 Stream2 */
    .word DMA1_Stream3_IRQHandler           /* 14: DMA1 Stream3 */
    .word DMA1_Stream4_IRQHandler           /* 15: DMA1 Stream4 */
    .word DMA1_Stream5_IRQHandler           /* 16: DMA1 Stream5 */
    .word DMA1_Stream6_IRQHandler           /* 17: DMA1 Stream6 */
    .word ADC1_2_IRQHandler                 /* 18: ADC1/2 */
    .word CAN1_TX_IRQHandler                /* 19: CAN1 TX */
    .word CAN1_RX0_IRQHandler               /* 20: CAN1 RX0 */
    .word CAN1_RX1_IRQHandler               /* 21: CAN1 RX1 */
    .word CAN1_SCE_IRQHandler               /* 22: CAN1 SCE */
    .word EXTI9_5_IRQHandler                /* 23: EXTI[9:5] */
    .word TIM1_BRK_IRQHandler               /* 24: TIM1 Break */
    .word TIM1_UP_IRQHandler                /* 25: TIM1 Update */
    .word TIM1_TRG_COM_IRQHandler           /* 26: TIM1 Trig/Comm */
    .word TIM1_CC_IRQHandler                /* 27: TIM1 Capture */
    .word TIM2_IRQHandler                   /* 28: TIM2 */
    .word TIM3_IRQHandler                   /* 29: TIM3 */
    .word TIM4_IRQHandler                   /* 30: TIM4 */
    .word I2C1_EV_IRQHandler                /* 31: I2C1 Event */
    .word I2C1_ER_IRQHandler                /* 32: I2C1 Error */
    .word I2C2_EV_IRQHandler                /* 33: I2C2 Event */
    .word I2C2_ER_IRQHandler                /* 34: I2C2 Error */
    .word SPI1_IRQHandler                   /* 35: SPI1 */
    .word SPI2_IRQHandler                   /* 36: SPI2 */
    .word USART1_IRQHandler                 /* 37: USART1 */
    .word USART2_IRQHandler                 /* 38: USART2 */
    .word USART3_IRQHandler                 /* 39: USART3 */
    .word EXTI15_10_IRQHandler              /* 40: EXTI[15:10] */
    .word RTC_Alarm_IRQHandler              /* 41: RTC Alarm */
    .word 0                                 /* 42: Reserved */
    .word 0                                 /* 43: Reserved */
    .word 0                                 /* 44: Reserved */
    .word 0                                 /* 45: Reserved */
    .word HRTIM1_MASTER_IRQHandler          /* 46: HRTIM1 Master */
    .word TIM8_BRK_IRQHandler               /* 47: TIM8 Break */
    .word TIM8_UP_IRQHandler                /* 48: TIM8 Update */
    .word TIM8_TRG_COM_IRQHandler           /* 49: TIM8 Trig */
    .word TIM8_CC_IRQHandler                /* 50: TIM8 Capture */
    .word 0                                 /* 51: Reserved */
    .word 0                                 /* 52: Reserved */
    .word 0                                 /* 53: Reserved */
    .word 0                                 /* 54: Reserved */
    .word DMA1_Stream7_IRQHandler           /* 55: DMA1 Stream7 */
    .word FMC_IRQHandler                    /* 56: FMC */
    .word SDMMC1_IRQHandler                 /* 57: SDMMC1 */
    .word TIM5_IRQHandler                   /* 58: TIM5 */
    .word SPI3_IRQHandler                   /* 59: SPI3 */
    .word UART4_IRQHandler                  /* 60: UART4 */
    .word UART5_IRQHandler                  /* 61: UART5 */
    .word TIM6_DAC_IRQHandler               /* 62: TIM6/DAC */
    .word TIM7_IRQHandler                   /* 63: TIM7 */
    .word DMA2_Stream0_IRQHandler           /* 64: DMA2 Stream0 */
    .word DMA2_Stream1_IRQHandler           /* 65: DMA2 Stream1 */
    .word DMA2_Stream2_IRQHandler           /* 66: DMA2 Stream2 */
    .word DMA2_Stream3_IRQHandler           /* 67: DMA2 Stream3 */
    .word DMA2_Stream4_IRQHandler           /* 68: DMA2 Stream4 */
    .word 0                                 /* 69: Reserved */
    .word 0                                 /* 70: Reserved */
    .word CAN2_TX_IRQHandler                /* 71: CAN2 TX */
    .word CAN2_RX0_IRQHandler               /* 72: CAN2 RX0 */
    .word CAN2_RX1_IRQHandler               /* 73: CAN2 RX1 */
    .word CAN2_SCE_IRQHandler               /* 74: CAN2 SCE */
    .word 0                                 /* 75: Reserved */
    .word 0                                 /* 76: Reserved */
    .word OTG_FS_IRQHandler                 /* 77: OTG FS */
    .word DMA2_Stream5_IRQHandler           /* 78: DMA2 Stream5 */
    .word DMA2_Stream6_IRQHandler           /* 79: DMA2 Stream6 */
    .word DMA2_Stream7_IRQHandler           /* 80: DMA2 Stream7 */
    .word USART6_IRQHandler                 /* 81: USART6 */
    .word I2C3_EV_IRQHandler                /* 82: I2C3 Event */
    .word I2C3_ER_IRQHandler                /* 83: I2C3 Error */
    .word 0                                 /* 84: Reserved */
    .word 0                                 /* 85: Reserved */
    .word 0                                 /* 86: Reserved */
    .word SAI1_IRQHandler                   /* 87: SAI1 */
    .word 0                                 /* 88: Reserved */
    .word 0                                 /* 89: Reserved */
    .word 0                                 /* 90: Reserved */
    .word 0                                 /* 91: Reserved */
    .word 0                                 /* 92: Reserved */
    .word SDMMC2_IRQHandler                 /* 93: SDMMC2 */
    .word 0                                 /* 94: Reserved */
    .word 0                                 /* 95: Reserved */
    .word 0                                 /* 96: Reserved */
    .word 0                                 /* 97: Reserved */
    .word 0                                 /* 98: Reserved */
    .word SPDIF_RX_IRQHandler               /* 99: SPDIF_RX */
    .word HRTIM1_FLT_IRQHandler             /* 100: HRTIM1 Fault */
    .word 0                                 /* 101: Reserved */
    .word 0                                 /* 102: Reserved */
    .word 0                                 /* 103: Reserved */
    .word 0                                 /* 104: Reserved */
    .word 0                                 /* 105: Reserved */
    .word 0                                 /* 106: Reserved */
    .word 0                                 /* 107: Reserved */
    .word 0                                 /* 108: Reserved */
    .word 0                                 /* 109: Reserved */
    .word DFSDM1_FLT0_IRQHandler            /* 110: DFSDM1 Filter0 */
    .word 0                                 /* 111: Reserved */
    .word 0                                 /* 112: Reserved */
    .word 0                                 /* 113: Reserved */
    .word 0                                 /* 114: Reserved */
    .word UART7_IRQHandler                  /* 115: UART7 */
    .word UART8_IRQHandler                  /* 116: UART8 */
    .word 0                                 /* 117: Reserved */
    .word 0                                 /* 118: Reserved */
    .word SWPMI1_IRQHandler                 /* 119: SWPMI1 */
    .word LPTIM1_IRQHandler                 /* 120: LPTIM1 */
    .word LPTIM2_IRQHandler                 /* 121: LPTIM2 */
    .word LPUART1_IRQHandler                /* 122: LPUART1 */
    .word 0                                 /* 123: Reserved */
    .word 0                                 /* 124: Reserved */
    .word 0                                 /* 125: Reserved */
    .word 0                                 /* 126: Reserved */
    .word 0                                 /* 127: Reserved */
    .word 0                                 /* 128: Reserved */
    .word 0                                 /* 129: Reserved */
    .word 0                                 /* 130: Reserved */
    .word 0                                 /* 131: Reserved */
    .word MDIOS_IRQHandler                  /* 132: MDIOS */
    .word 0                                 /* 133: Reserved */
    .word 0                                 /* 134: Reserved */
    .word 0                                 /* 135: Reserved */
    .word 0                                 /* 136: Reserved */
    .word 0                                 /* 137: Reserved */
    .word 0                                 /* 138: Reserved */
    .word 0                                 /* 139: Reserved */
    .word CRS_IRQHandler                    /* 140: CRS */
    .word 0                                 /* 141: Reserved */
    .word 0                                 /* 142: Reserved */
    .word 0                                 /* 143: Reserved */
    .word OCTOSPI1_IRQHandler               /* 144: OCTOSPI1 */
    .word OCTOSPI2_IRQHandler               /* 145: OCTOSPI2 */
    .word 0                                 /* 146: Reserved */
    .word 0                                 /* 147: Reserved */
    .word 0                                 /* 148: Reserved */
    .word 0                                 /* 149: Reserved */
    .word 0                                 /* 150: Reserved */
    .word FMAC_IRQHandler                   /* 151: FMAC */
    .word CORDIC_IRQHandler                 /* 152: CORDIC */
    .word UART9_IRQHandler                  /* 153: UART9 */
    .word USART10_IRQHandler                /* 154: USART10 */

/* Weak aliases for all handlers */
.macro weak_alias name
    .weak \name
    .thumb_set \name, Default_Handler
.endm

    weak_alias NMI_Handler
    weak_alias HardFault_Handler
    weak_alias MemManage_Handler
    weak_alias BusFault_Handler
    weak_alias UsageFault_Handler
    weak_alias SVC_Handler
    weak_alias DebugMon_Handler
    weak_alias PendSV_Handler
    weak_alias SysTick_Handler

    weak_alias WWDG_IRQHandler
    weak_alias PVD_AVD_IRQHandler
    weak_alias TAMP_STAMP_IRQHandler
    weak_alias RTC_WKUP_IRQHandler
    weak_alias FLASH_IRQHandler
    weak_alias RCC_IRQHandler
    weak_alias EXTI0_IRQHandler
    weak_alias EXTI1_IRQHandler
    weak_alias EXTI2_IRQHandler
    weak_alias EXTI3_IRQHandler
    weak_alias EXTI4_IRQHandler
    weak_alias DMA1_Stream0_IRQHandler
    weak_alias DMA1_Stream1_IRQHandler
    weak_alias DMA1_Stream2_IRQHandler
    weak_alias DMA1_Stream3_IRQHandler
    weak_alias DMA1_Stream4_IRQHandler
    weak_alias DMA1_Stream5_IRQHandler
    weak_alias DMA1_Stream6_IRQHandler
    weak_alias ADC1_2_IRQHandler
    weak_alias CAN1_TX_IRQHandler
    weak_alias CAN1_RX0_IRQHandler
    weak_alias CAN1_RX1_IRQHandler
    weak_alias CAN1_SCE_IRQHandler
    weak_alias EXTI9_5_IRQHandler
    weak_alias TIM1_BRK_IRQHandler
    weak_alias TIM1_UP_IRQHandler
    weak_alias TIM1_TRG_COM_IRQHandler
    weak_alias TIM1_CC_IRQHandler
    weak_alias TIM2_IRQHandler
    weak_alias TIM3_IRQHandler
    weak_alias TIM4_IRQHandler
    weak_alias I2C1_EV_IRQHandler
    weak_alias I2C1_ER_IRQHandler
    weak_alias I2C2_EV_IRQHandler
    weak_alias I2C2_ER_IRQHandler
    weak_alias SPI1_IRQHandler
    weak_alias SPI2_IRQHandler
    weak_alias USART1_IRQHandler
    weak_alias USART2_IRQHandler
    weak_alias USART3_IRQHandler
    weak_alias EXTI15_10_IRQHandler
    weak_alias RTC_Alarm_IRQHandler
    weak_alias HRTIM1_MASTER_IRQHandler
    weak_alias TIM8_BRK_IRQHandler
    weak_alias TIM8_UP_IRQHandler
    weak_alias TIM8_TRG_COM_IRQHandler
    weak_alias TIM8_CC_IRQHandler
    weak_alias DMA1_Stream7_IRQHandler
    weak_alias FMC_IRQHandler
    weak_alias SDMMC1_IRQHandler
    weak_alias TIM5_IRQHandler
    weak_alias SPI3_IRQHandler
    weak_alias UART4_IRQHandler
    weak_alias UART5_IRQHandler
    weak_alias TIM6_DAC_IRQHandler
    weak_alias TIM7_IRQHandler
    weak_alias DMA2_Stream0_IRQHandler
    weak_alias DMA2_Stream1_IRQHandler
    weak_alias DMA2_Stream2_IRQHandler
    weak_alias DMA2_Stream3_IRQHandler
    weak_alias DMA2_Stream4_IRQHandler
    weak_alias CAN2_TX_IRQHandler
    weak_alias CAN2_RX0_IRQHandler
    weak_alias CAN2_RX1_IRQHandler
    weak_alias CAN2_SCE_IRQHandler
    weak_alias OTG_FS_IRQHandler
    weak_alias DMA2_Stream5_IRQHandler
    weak_alias DMA2_Stream6_IRQHandler
    weak_alias DMA2_Stream7_IRQHandler
    weak_alias USART6_IRQHandler
    weak_alias I2C3_EV_IRQHandler
    weak_alias I2C3_ER_IRQHandler
    weak_alias SAI1_IRQHandler
    weak_alias SDMMC2_IRQHandler
    weak_alias SPDIF_RX_IRQHandler
    weak_alias HRTIM1_FLT_IRQHandler
    weak_alias DFSDM1_FLT0_IRQHandler
    weak_alias UART7_IRQHandler
    weak_alias UART8_IRQHandler
    weak_alias SWPMI1_IRQHandler
    weak_alias LPTIM1_IRQHandler
    weak_alias LPTIM2_IRQHandler
    weak_alias LPUART1_IRQHandler
    weak_alias MDIOS_IRQHandler
    weak_alias CRS_IRQHandler
    weak_alias OCTOSPI1_IRQHandler
    weak_alias OCTOSPI2_IRQHandler
    weak_alias FMAC_IRQHandler
    weak_alias CORDIC_IRQHandler
    weak_alias UART9_IRQHandler
    weak_alias USART10_IRQHandler

.end
