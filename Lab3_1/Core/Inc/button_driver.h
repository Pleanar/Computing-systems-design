/*
 * button_driver.h
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_BUTTON_DRIVER_H_
#define SRC_BUTTON_DRIVER_H_

#include "stm32f4xx_hal.h"

#define BUTTON_PIN       GPIO_PIN_15
#define BUTTON_GPIO_PORT GPIOC
#define BUTTON_DEBOUNCE_TIME 50

GPIO_PinState Button_ReadRaw(void);
GPIO_PinState Button_Read(void);

#endif /* SRC_BUTTON_DRIVER_H_ */
