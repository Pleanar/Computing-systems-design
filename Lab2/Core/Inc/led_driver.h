/*
 * led_driver.h
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_LED_DRIVER_H_
#define SRC_LED_DRIVER_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define GPIO_PIN_GREEN GPIO_PIN_13
#define GPIO_PIN_YELLOW GPIO_PIN_14
#define GPIO_PIN_RED GPIO_PIN_15

void LED_Init(void);
void LED_SetState(uint16_t pin, GPIO_PinState state);
void LED_Off(uint16_t pin);
void LED_On(uint16_t pin);
void LED_Toggle(uint16_t pin);

#endif /* SRC_LED_DRIVER_H_ */
