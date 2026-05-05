/*
 * drv_serial.h - UART driver header for STM32H743
 */

#ifndef _DRV_SERIAL_STM32H7XX_H_
#define _DRV_SERIAL_STM32H7XX_H_

#include "stm32h7xx.h"
#include "device.h"
#include "serial.h"
#include "drv_gpio.h"

/*
 * UART data structure: associates a USART peripheral with its
 * TX/RX GPIO pins and interrupt configuration.
 */
struct stm32h7xx_uart_data_s {
    USART_TypeDef           *USARTx;
    uint32_t                 clock_bus;   /* RCC offset (e.g. RCC_APB2ENR) */
    uint32_t                 clock_bit;   /* enable bit (e.g. RCC_APB2ENR_USART1) */
    uint8_t                  irq_pre_pri;
    uint8_t                  irq_sub_pri;
    IRQn_Type                irq;
    struct stm32h7xx_gpio_s *txd;         /* set separately after init */
    struct stm32h7xx_gpio_s *rxd;
};

/* USART pin definitions (H7) */

/* USART1 */
#define STM32H7XX_UART1_TXD_PA9   {GPIO_PIN_9,  GPIOA, GPIO_AF7, RCC_AHB4ENR_GPIOA}
#define STM32H7XX_UART1_RXD_PA10  {GPIO_PIN_10, GPIOA, GPIO_AF7, RCC_AHB4ENR_GPIOA}
#define STM32H7XX_UART1_DATA      {USART1, RCC_APB2ENR, RCC_APB2ENR_USART1, 9, 0, USART1_IRQn}

/* USART2 */
#define STM32H7XX_UART2_TXD_PD5   {GPIO_PIN_5,  GPIOD, GPIO_AF7, RCC_AHB4ENR_GPIOD}
#define STM32H7XX_UART2_RXD_PD6   {GPIO_PIN_6,  GPIOD, GPIO_AF7, RCC_AHB4ENR_GPIOD}
#define STM32H7XX_UART2_DATA      {USART2, RCC_APB1LENR, RCC_APB1LENR_USART2, 9, 0, USART2_IRQn}

/* USART3 */
#define STM32H7XX_UART3_TXD_PD8   {GPIO_PIN_8,  GPIOD, GPIO_AF7, RCC_AHB4ENR_GPIOD}
#define STM32H7XX_UART3_RXD_PD9   {GPIO_PIN_9,  GPIOD, GPIO_AF7, RCC_AHB4ENR_GPIOD}
#define STM32H7XX_UART3_DATA      {USART3, RCC_APB1LENR, RCC_APB1LENR_USART3, 9, 0, USART3_IRQn}

/* UART4 */
#define STM32H7XX_UART4_TXD_PA0   {GPIO_PIN_0,  GPIOA, GPIO_AF8, RCC_AHB4ENR_GPIOA}
#define STM32H7XX_UART4_RXD_PA1   {GPIO_PIN_1,  GPIOA, GPIO_AF8, RCC_AHB4ENR_GPIOA}
#define STM32H7XX_UART4_DATA      {UART4, RCC_APB1LENR, RCC_APB1LENR_UART4, 9, 0, UART4_IRQn}

/* UART5 */
#define STM32H7XX_UART5_TXD_PC12  {GPIO_PIN_12, GPIOC, GPIO_AF8, RCC_AHB4ENR_GPIOC}
#define STM32H7XX_UART5_RXD_PD2   {GPIO_PIN_2,  GPIOD, GPIO_AF8, RCC_AHB4ENR_GPIOD}
#define STM32H7XX_UART5_DATA      {UART5, RCC_APB1LENR, RCC_APB1LENR_UART5, 9, 0, UART5_IRQn}

/* USART6 */
#define STM32H7XX_UART6_TXD_PC6   {GPIO_PIN_6,  GPIOC, GPIO_AF7, RCC_AHB4ENR_GPIOC}
#define STM32H7XX_UART6_RXD_PC7   {GPIO_PIN_7,  GPIOC, GPIO_AF7, RCC_AHB4ENR_GPIOC}
#define STM32H7XX_UART6_DATA      {USART6, RCC_APB2ENR, RCC_APB2ENR_USART6, 9, 0, USART6_IRQn}

/* UART7 */
#define STM32H7XX_UART7_TXD_PE8   {GPIO_PIN_8,  GPIOE, GPIO_AF7, RCC_AHB4ENR_GPIOE}
#define STM32H7XX_UART7_RXD_PE7   {GPIO_PIN_7,  GPIOE, GPIO_AF7, RCC_AHB4ENR_GPIOE}
#define STM32H7XX_UART7_DATA       {UART7, RCC_APB1LENR, RCC_APB1LENR_UART7, 9, 0, UART7_IRQn}

/* UART8 */
#define STM32H7XX_UART8_TXD_PE1   {GPIO_PIN_1,  GPIOE, GPIO_AF8, RCC_AHB4ENR_GPIOE}
#define STM32H7XX_UART8_RXD_PE0   {GPIO_PIN_0,  GPIOE, GPIO_AF8, RCC_AHB4ENR_GPIOE}
#define STM32H7XX_UART8_DATA       {UART8, RCC_APB1LENR, RCC_APB1LENR_UART8, 9, 0, UART8_IRQn}

/* Register a serial device with the litos device layer */
void stm32h7_serial_register(const char *name, struct lt_serial_s *serial,
                             struct stm32h7xx_uart_data_s *uart, uint16_t flag);

/* Serial ISR handler table (shared with stm32h7xx_it.c) */
extern struct lt_serial_s *h7_serial[8];

#endif /* _DRV_SERIAL_STM32H7XX_H_ */
