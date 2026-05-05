#ifndef _DRV_GPIO_STM32H7XX_H_
#define _DRV_GPIO_STM32H7XX_H_

#include "stm32h7xx.h"

/*
 * GPIO pin descriptor for STM32H7
 */
struct stm32h7xx_gpio_s {
    uint32_t      pin;        /* GPIO_PIN_x */
    GPIO_TypeDef *port;       /* GPIOA, GPIOB, etc. */
    uint32_t      alternate;  /* GPIO_AFx */
    uint32_t      clock;      /* RCC_AHB4ENR_GPIOx */
};

#endif /* _DRV_GPIO_STM32H7XX_H_ */
