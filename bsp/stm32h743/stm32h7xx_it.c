/*
 * stm32h7xx_it.c - Interrupt handlers for STM32H743
 * All unused handlers map to Default_Handler (via startup weak aliases).
 * Only USART RX/TX interrupts are implemented.
 */

#include "stm32h7xx_it.h"
#include "drv_serial.h"   /* for stm32h7xx_uart_data_s */
#include "device.h"
#include "serial.h"

/* Serial ISR lookup table */
extern struct lt_serial_s *h7_serial[8];
extern void serial_isr(struct lt_serial_s *serial, int32_t type);

/* Generic serial ISR */
#define H7_SERIAL_ISR(idx)                                              \
    do {                                                                \
        struct lt_serial_s *s = h7_serial[idx];                         \
        if (!s) break;                                                  \
        struct stm32h7xx_uart_data_s *port =                            \
            (struct stm32h7xx_uart_data_s *)s->priv;                    \
        USART_TypeDef *usart = port->USARTx;                            \
        uint32_t isr = usart->ISR;                                      \
        if (isr & USART_ISR_RXNE) {                                     \
            volatile uint32_t dummy = usart->RDR; /* clear RXNE */      \
            (void)dummy;                                                \
            serial_isr(s, SERIAL_INT_RXDONE);                           \
        }                                                               \
        if (isr & USART_ISR_TC) {                                       \
            usart->ICR = USART_ISR_TC;   /* clear TC */                 \
            serial_isr(s, SERIAL_INT_TXDONE);                           \
        }                                                               \
    } while(0)

/* ========== Core Exception Handlers ========== */

void NMI_Handler(void)        { __disable_irq(); while(1); }
void HardFault_Handler(void)  { __disable_irq(); while(1); }
void MemManage_Handler(void)  { __disable_irq(); while(1); }
void BusFault_Handler(void)   { __disable_irq(); while(1); }
void UsageFault_Handler(void) { __disable_irq(); while(1); }
void SVC_Handler(void)        {}
void DebugMon_Handler(void)   {}
void PendSV_Handler(void)     {}
void SysTick_Handler(void)    {}

/* ========== USART Handlers ========== */

void USART1_IRQHandler(void) { H7_SERIAL_ISR(0); }
void USART2_IRQHandler(void) { H7_SERIAL_ISR(1); }
void USART3_IRQHandler(void) { H7_SERIAL_ISR(2); }
void UART4_IRQHandler(void)  { H7_SERIAL_ISR(3); }
void UART5_IRQHandler(void)  { H7_SERIAL_ISR(4); }
void USART6_IRQHandler(void) { H7_SERIAL_ISR(5); }
void UART7_IRQHandler(void)  { H7_SERIAL_ISR(6); }
void UART8_IRQHandler(void)  { H7_SERIAL_ISR(7); }

/* ========== DMA Stubs (not used in initial H7 driver) ========== */

void DMA1_Stream0_IRQHandler(void)  {}
void DMA1_Stream1_IRQHandler(void)  {}
void DMA1_Stream2_IRQHandler(void)  {}
void DMA1_Stream3_IRQHandler(void)  {}
void DMA1_Stream4_IRQHandler(void)  {}
void DMA1_Stream5_IRQHandler(void)  {}
void DMA1_Stream6_IRQHandler(void)  {}
void DMA1_Stream7_IRQHandler(void)  {}
void DMA2_Stream0_IRQHandler(void)  {}
void DMA2_Stream1_IRQHandler(void)  {}
void DMA2_Stream2_IRQHandler(void)  {}
void DMA2_Stream3_IRQHandler(void)  {}
void DMA2_Stream4_IRQHandler(void)  {}
void DMA2_Stream5_IRQHandler(void)  {}
void DMA2_Stream6_IRQHandler(void)  {}
void DMA2_Stream7_IRQHandler(void)  {}
