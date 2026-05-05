/*
 * Minimal system_stm32h7xx.c for STM32H743.
 * Initializes HSI as system clock at 64MHz.
 * Designed for litos-bootloader - no PLL, keeps it simple.
 */

#include "stm32h7xx.h"

uint32_t SystemCoreClock = 64000000;
uint32_t D1CoreDomainClock = 64000000;

/**
 * SystemInit - minimal hardware setup
 * - Enables FPU (CP10, CP11 full access)
 * - Configures flash wait states for 64MHz @ 3.3V
 * - Sets HSI as system clock
 */
void SystemInit(void)
{
    /* FPU: Enable CP10, CP11 full access */
    volatile uint32_t *cpacr = (volatile uint32_t *)0xE000ED88;
    *cpacr = (*cpacr & ~0x00F00000UL) | 0x00F00000UL;

    /* Disable caches first for clean init */
    FLASH->ACR &= ~(FLASH_ACR_ICEN | FLASH_ACR_DCEN);
    __DSB();
    __ISB();

    /* Configure flash: 4 wait-states for 64MHz, enable prefetch + caches */
    FLASH->ACR = (4 << 0)              /* LATENCY = 4 wait states */
                | FLASH_ACR_PRFTEN     /* Prefetch enable */
                | FLASH_ACR_ICEN       /* Instruction cache */
                | FLASH_ACR_DCEN       /* Data cache */
                | FLASH_ACR_WRHIGHFREQ;/* Write high frequency (>30MHz) */

    __DSB();
    __ISB();

    /* Ensure HSI is on and selected as system clock */
    uint32_t cr = RCC_REG(RCC_CR);
    cr |= 0x00000001UL;                /* HSION */
    RCC_REG(RCC_CR) = cr;
    while (!(RCC_REG(RCC_CR) & 0x00000002UL));  /* Wait for HSIRDY */

    /* Select HSI as system clock */
    RCC_REG(RCC_CFGR) &= ~0x00000007UL; /* SW = 000 (HSI) */
    while ((RCC_REG(RCC_CFGR) & 0x0C) != 0); /* Wait for SWS = HSI */
}
