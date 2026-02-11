/*
 * button_driver.c
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#include "button_driver.h"

#define BUTTON_DEBOUNCE_TIME 50

static GPIO_PinState lastStableState = GPIO_PIN_SET;
static GPIO_PinState lastReading = GPIO_PIN_SET;
static uint32_t lastDebounceTime = 0;

// Read the button state raw (with bounce)
GPIO_PinState Button_ReadRaw(void) {
  return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15);
}

// Read the button state without bounce
GPIO_PinState Button_Read(void) {
    GPIO_PinState currentReading = Button_ReadRaw();

    if (currentReading != lastReading) {
        lastDebounceTime = HAL_GetTick();
    }

    if ((HAL_GetTick() - lastDebounceTime) > BUTTON_DEBOUNCE_TIME) {
        if (currentReading != lastStableState) {
            lastStableState = currentReading;
        }
    }

    lastReading = currentReading;
    return lastStableState;
}
