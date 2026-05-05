/*
 * drv_serial.c - UART driver for STM32H743
 * Interrupt-based TX/RX on the litos serial abstraction.
 * Matches the F4 driver's interface pattern for binary compatibility.
 */

#include "drv_serial.h"
#include "device.h"
#include "serial.h"

/* Maximum serial instances */
#define STM32_SERIAL_MAX  8

/* ISR lookup table - shared with stm32h7xx_it.c */
struct lt_serial_s *h7_serial[STM32_SERIAL_MAX];

/* Initialize UART GPIO pins (alternate function) */
static void h7_uart_gpio_init(struct stm32h7xx_uart_data_s *port)
{
    /* Enable GPIO clock */
    RCC_REG(RCC_AHB4ENR) |= port->txd->clock;
    if (port->txd->port != port->rxd->port) {
        RCC_REG(RCC_AHB4ENR) |= port->rxd->clock;
    }

    uint32_t pos;
    uint32_t alt = port->txd->alternate;

    /* TX pin: alternate function, push-pull */
    pos = 0;
    while ((1UL << (pos / 2)) != port->txd->pin) pos += 2;
    port->txd->port->MODER   = (port->txd->port->MODER & ~(0x03UL << pos))
                               | (GPIO_MODER_ALTERNATE << pos);
    port->txd->port->OTYPER  &= ~port->txd->pin;
    port->txd->port->OSPEEDR |= (0x03UL << pos);
    port->txd->port->PUPDR   &= ~(0x03UL << pos);
    if (pos < 16)
        port->txd->port->AFR[0] = (port->txd->port->AFR[0] & ~(0x0FUL << (pos * 2)))
                                   | (alt << (pos * 2));
    else
        port->txd->port->AFR[1] = (port->txd->port->AFR[1] & ~(0x0FUL << ((pos - 16) * 2)))
                                   | (alt << ((pos - 16) * 2));

    /* RX pin: alternate function, input */
    pos = 0;
    while ((1UL << (pos / 2)) != port->rxd->pin) pos += 2;
    port->rxd->port->MODER   = (port->rxd->port->MODER & ~(0x03UL << pos))
                               | (GPIO_MODER_ALTERNATE << pos);
    port->rxd->port->PUPDR   &= ~(0x03UL << pos);
    if (pos < 16)
        port->rxd->port->AFR[0] = (port->rxd->port->AFR[0] & ~(0x0FUL << (pos * 2)))
                                   | (alt << (pos * 2));
    else
        port->rxd->port->AFR[1] = (port->rxd->port->AFR[1] & ~(0x0FUL << ((pos - 16) * 2)))
                                   | (alt << ((pos - 16) * 2));
}

/* Configure UART registers */
static int32_t h7_uart_config(struct lt_serial_s *serial, struct lt_serial_cfg_s *cfg)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    /* Enable peripheral clock */
    RCC_REG(port->clock_bus) |= port->clock_bit;

    usart->CR1 = 0;  /* disable + reset */

    uint32_t pclk = HSI_VALUE;
    uint32_t brr = (pclk + (cfg->buad_rate / 2)) / cfg->buad_rate;
    usart->BRR = brr;

    /* Data bits */
    if (cfg->data_bits == DATA_BITS_9) {
        usart->CR1 |= USART_CR1_M0;
    } else if (cfg->data_bits == DATA_BITS_7) {
        usart->CR1 |= USART_CR1_M1;
    }

    /* Parity */
    if (cfg->parity == PARITY_EVEN) {
        usart->CR1 |= USART_CR1_PCE;
    } else if (cfg->parity == PARITY_ODD) {
        usart->CR1 |= USART_CR1_PCE | USART_CR1_PS;
    }

    /* Stop bits */
    if (cfg->stop_bits == STOP_BITS_2) {
        usart->CR2 |= (0x03 << 12);
    }

    /* Enable TX, RX */
    usart->CR1 |= USART_CR1_TE | USART_CR1_RE;
    usart->CR1 |= USART_CR1_UE;

    return 0;
}

/* Full UART init */
static int32_t h7_uart_init(struct lt_serial_s *serial)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    h7_uart_gpio_init(port);
    h7_uart_config(serial, &serial->cfg);

    /* NVIC */
    NVIC_SetPriority(port->irq, NVIC_EncodePriority(
        NVIC_GetPriorityGrouping(), port->irq_pre_pri, port->irq_sub_pri));
    NVIC_EnableIRQ(port->irq);

    /* Enable RXNE interrupt */
    usart->CR1 |= USART_CR1_RXNEIE;

    return 0;
}

/* UART deinit */
static int32_t h7_uart_deinit(struct lt_serial_s *serial)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    NVIC_DisableIRQ(port->irq);
    usart->CR1 = 0;
    return 0;
}

/* Polling putc */
static int32_t h7_putc(struct lt_serial_s *serial, unsigned char ch)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    while (!(usart->ISR & USART_ISR_TXE));
    usart->TDR = ch;
    return 1;
}

/* getc: polling + ISR fallback */
static int32_t h7_getc(struct lt_serial_s *serial, unsigned char *ch)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    if (usart->ISR & USART_ISR_RXNE) {
        *ch = (uint8_t)usart->RDR;
        return 1;
    }
    return 0;
}

/* Enable IRQ */
static void h7_enable_irq(struct lt_serial_s *serial, int32_t type)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    switch (type) {
        case SERIAL_INT_TXDONE: usart->CR1 |= USART_CR1_TCIE;   break;
        case SERIAL_INT_RXDONE: usart->CR1 |= USART_CR1_RXNEIE; break;
        case SERIAL_INT_IDLE:   usart->CR1 |= USART_CR1_IDLEIE; break;
    }
}

/* Disable IRQ */
static void h7_disable_irq(struct lt_serial_s *serial, int32_t type)
{
    struct stm32h7xx_uart_data_s *port = (struct stm32h7xx_uart_data_s *)serial->priv;
    USART_TypeDef *usart = port->USARTx;

    switch (type) {
        case SERIAL_INT_TXDONE: usart->CR1 &= ~USART_CR1_TCIE;   break;
        case SERIAL_INT_RXDONE: usart->CR1 &= ~USART_CR1_RXNEIE; break;
        case SERIAL_INT_IDLE:   usart->CR1 &= ~USART_CR1_IDLEIE; break;
    }
}

/* Register function - matches F4 interface pattern */
void stm32h7_serial_register(const char *name, struct lt_serial_s *serial,
                              struct stm32h7xx_uart_data_s *uart, uint16_t flag)
{
    serial->putc        = h7_putc;
    serial->getc        = h7_getc;
    serial->enable_irq  = h7_enable_irq;
    serial->disable_irq = h7_disable_irq;
    serial->init        = h7_uart_init;
    serial->deinit      = h7_uart_deinit;
    serial->configure   = h7_uart_config;
    serial->cfg         = serial_default_cfg;
    serial->priv        = uart;

    /* Register with device layer */
    lt_dev_register((struct lt_dev_s *)serial, name, flag);

    /* Fill ISR lookup */
    if (uart->USARTx == USART1) h7_serial[0] = serial;
    if (uart->USARTx == USART2) h7_serial[1] = serial;
    if (uart->USARTx == USART3) h7_serial[2] = serial;
    if (uart->USARTx == UART4)  h7_serial[3] = serial;
    if (uart->USARTx == UART5)  h7_serial[4] = serial;
    if (uart->USARTx == USART6) h7_serial[5] = serial;
    if (uart->USARTx == UART7)  h7_serial[6] = serial;
    if (uart->USARTx == UART8)  h7_serial[7] = serial;
}
