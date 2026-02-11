/*
 * led_driver.c
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#include "led_driver.h"

LED_DriverState_t led_state;

void LED_Init(TIM_HandleTypeDef *htim) {
	led_state.htim = htim;
}

void LED_SetBrightness(LED_Color_t color, uint16_t level) {
    if (level > 100) level = 100;

    switch (color) {
    	case (LED_GREEN):
    	    __HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_2, level);
    		break;
    	case (LED_YELLOW):
    		LED_Off(LED_RED);
    	    __HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_3, level);
    		break;
    	case (LED_RED):
    	    LED_Off(LED_YELLOW);
    	    __HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_4, level);
    		break;
    	default:
    		break;
    }
}

void LED_On(LED_Color_t color) {
	LED_SetBrightness(color, 100);
}

void LED_Off(LED_Color_t color) {
	switch (color) {
		case (LED_GREEN):
			__HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_2, 0);
			break;
		case (LED_YELLOW):
			__HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_3, 0);
			break;
		case (LED_RED):
			__HAL_TIM_SET_COMPARE(led_state.htim, TIM_CHANNEL_4, 0);
			break;
		default:
			break;
	}
}

void LED_OffAll(void) {
	LED_Off(LED_GREEN);
	LED_Off(LED_YELLOW);
	LED_Off(LED_RED);
}
