#ifndef __BOARD_H743_H
#define __BOARD_H743_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx.h"

/* Bootloader 配置 */
#define APP_LOAD_ADDRESS            0x08020000   /* 应用程序起始地址 (跳过首个128KB扇区) */

/* NVIC Priority Group */
#ifndef NVIC_PRIORITYGROUP_4
#define NVIC_PRIORITYGROUP_4         ((uint32_t)0x00000003) /*!< 4 bits for pre-emption priority,
                                                                 0 bit  for subpriority */
#endif

/* LED GPIO 定义 (PB0, PB1) */
#define LED1_GPIO_PORT              GPIOB
#define LED1_GPIO_PIN               GPIO_PIN_0
#define LED1_GPIO_CLK               RCC_AHB4ENR_GPIOB

#define LED2_GPIO_PORT              GPIOB
#define LED2_GPIO_PIN               GPIO_PIN_1
#define LED2_GPIO_CLK               RCC_AHB4ENR_GPIOB

/* Function prototypes */
void        Error_Handler(void);
void        board_initialize(void);
int         board_jump_to_app(void);
extern uint32_t    SystemCoreClock;   /* defined in system_stm32h7xx.c */

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_H743_H */
