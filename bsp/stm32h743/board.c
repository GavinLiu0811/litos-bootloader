/*
 * board.c - Board initialization for STM32H743
 */

#include "board.h"
#include "drv_serial.h"

/* Flash driver registration - defined in drv_flashio.c */
extern int32_t flash_dev_register(void);

void Error_Handler(void)
{
    __disable_irq();
    while (1);
}

/*
 * CPU core init: NVIC grouping, SysTick, etc.
 */
static void cpu_init(void)
{
    /* Set priority grouping: 4 bits for preempt, 0 for sub */
    volatile uint32_t *aircr = (volatile uint32_t *)0xE000ED0CUL;
    *aircr = (0x5FA << 16) | (*aircr & ~0x700) | NVIC_PRIORITYGROUP_4;

    /* SysTick: lowest priority */
    NVIC_SetPriority(SysTick_IRQn, NVIC_EncodePriority(
        NVIC_GetPriorityGrouping(), 15, 0));
}

/*
 * PWM placeholder (can register PWM driver if needed)
 */
int32_t stm32h7xx_pwm_register(void) { return 0; }

/*
 * GPIO device registration (declared in drv_gpio.c)
 */
int32_t stm32h7xx_gpio_register(void);

/* ========== UART Pin/Data Definitions ========== */

/* USART1: PA9(TX) PA10(RX) */
struct stm32h7xx_gpio_s h7_uart1_txd = STM32H7XX_UART1_TXD_PA9;
struct stm32h7xx_gpio_s h7_uart1_rxd = STM32H7XX_UART1_RXD_PA10;
struct stm32h7xx_uart_data_s h7_uart1_data = STM32H7XX_UART1_DATA;
struct lt_serial_s h7_serial1;

/* USART6: PC6(TX) PC7(RX) */
struct stm32h7xx_gpio_s h7_uart6_txd  = STM32H7XX_UART6_TXD_PC6;
struct stm32h7xx_gpio_s h7_uart6_rxd  = STM32H7XX_UART6_RXD_PC7;
struct stm32h7xx_uart_data_s h7_uart6_data = STM32H7XX_UART6_DATA;
struct lt_serial_s h7_serial6;

/* ========== Board Initialization ========== */

void board_initialize(void)
{
    cpu_init();
    lt_dev_init();

    /* Register serial devices */
    h7_uart1_data.txd = &h7_uart1_txd;
    h7_uart1_data.rxd = &h7_uart1_rxd;
    stm32h7_serial_register("ttyS1", &h7_serial1, &h7_uart1_data,
                             LT_DEVICE_FLAG_INT_RX | LT_DEVICE_FLAG_INT_TX | O_RDWR);

    h7_uart6_data.txd = &h7_uart6_txd;
    h7_uart6_data.rxd = &h7_uart6_rxd;
    stm32h7_serial_register("ttyS6", &h7_serial6, &h7_uart6_data,
                             LT_DEVICE_FLAG_INT_RX | LT_DEVICE_FLAG_INT_TX | O_RDWR);

    /* Register GPIO */
    stm32h7xx_gpio_register();

    /* Register flash */
    flash_dev_register();
}

/* ========== Jump to Application ========== */

static void board_deinit(void)
{
    /* Disable GPIO clocks */
    RCC_REG(RCC_AHB4ENR) &= ~(RCC_AHB4ENR_GPIOA | RCC_AHB4ENR_GPIOB
                              | RCC_AHB4ENR_GPIOC | RCC_AHB4ENR_GPIOD
                              | RCC_AHB4ENR_GPIOE);

    /* Disable UART clocks */
    RCC_REG(RCC_APB2ENR) &= ~(RCC_APB2ENR_USART1 | RCC_APB2ENR_USART6);
    RCC_REG(RCC_APB1LENR) &= ~(RCC_APB1LENR_UART4 | RCC_APB1LENR_UART5);

    /* Disable DMA */
    RCC_REG(RCC_AHB1ENR) &= ~(RCC_AHB1ENR_DMA1 | RCC_AHB1ENR_DMA2);

    /* Disable SysTick */
    SysTick_CTRL = 0;

    /* Disable interrupts */
    __disable_irq();

    /* Reset NVIC */
    for (int i = 0; i < 8; i++) NVIC_ICER[i] = 0xFFFFFFFF;
    for (int i = 0; i < 240; i++) NVIC_IPR[i] = 0;

    __DSB();
    __ISB();
}

__STATIC_INLINE void board_do_jump(uint32_t stacktop, uint32_t entrypoint)
{
    __ASM volatile(
        "msr msp, %0    \n"
        "bx     %1      \n"
        : : "r"(stacktop), "r"(entrypoint) :);
}

int board_jump_to_app(void)
{
    const uint32_t *app_base = (const uint32_t *)APP_LOAD_ADDRESS;

    /* Check if valid vector table (first word is stack pointer, not all 0xFF) */
    if (app_base[0] == 0xFFFFFFFF) {
        return -1;
    }

    board_deinit();

    /* Set vector table offset */
    SCB_VTOR = (uint32_t)app_base;

    __DSB();
    __ISB();

    board_do_jump(app_base[0], app_base[1]);
    return 0;
}
