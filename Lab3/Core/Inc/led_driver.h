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

typedef enum {
	LED_GREEN = 0,
	LED_YELLOW = 1,
	LED_RED = 2
} LED_Color_t;

typedef struct {
	TIM_HandleTypeDef *htim;
} LED_DriverState_t;

extern LED_DriverState_t led_state;

void LED_Init(TIM_HandleTypeDef *htim);
void LED_SetBrightness(LED_Color_t color, uint16_t level);
void LED_On(LED_Color_t color);
void LED_Off(LED_Color_t color);
void LED_OffAll(void);

#endif /* SRC_LED_DRIVER_H_ */
