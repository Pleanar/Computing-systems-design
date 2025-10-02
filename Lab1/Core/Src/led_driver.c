/*
 * led_driver.c
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#include "led_driver.h"

// Set state of LED - on/off
void LED_SetState(uint16_t pin, GPIO_PinState state) {
  HAL_GPIO_WritePin(GPIOD, pin, state);
}

// Set state of LED - off
void LED_Off(uint16_t pin) {
  LED_SetState(pin, GPIO_PIN_RESET);
}

// Set state of LED - on
void LED_On(uint16_t pin) {
  LED_SetState(pin, GPIO_PIN_SET);
}

// Change state of LED to opposite
void LED_Toggle(uint16_t pin) {
  HAL_GPIO_TogglePin(GPIOD, pin);
}
