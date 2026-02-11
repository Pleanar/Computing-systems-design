/*
 * garland_driver.c
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#include "garland_driver.h"
#include "led_driver.h"
#include "stm32f4xx_hal.h"
#include <string.h>

GarlandState_t garland;

void Garland_Init(GarlandState_t *garland) {
  if (!garland) return;
  garland->mode = 0;
  if (GARLAND_CUSTOM_COUNT > 0) {
	garland->replace_mode = GARLAND_PREDEFINED_COUNT;
  } else {
	garland->replace_mode = 0;
  }
  memset(garland->steps_count, 0, sizeof(garland->steps_count));
  memset(garland->steps, 0, sizeof(garland->steps));
  memset(garland->states, 0, sizeof(garland->states));
  memset(garland->last_ticks, 0, sizeof(garland->last_ticks));
  memset(garland->frequencies, 0, sizeof(garland->frequencies));
  for (int i = 0; i < GARLAND_PREDEFINED_COUNT; i++) {
    switch (i) {
	  case 0:
		garland->steps_count[i] = 2;
		garland->states[i][0] = GPIO_PIN_GREEN;
		garland->states[i][1] = 0;
		garland->frequencies[i] = GARLAND_FREQ_SLOW;
		break;
	  case 1:
		garland->steps_count[i] = 2;
		garland->states[i][0] = GPIO_PIN_YELLOW;
		garland->states[i][1] = 0;
		garland->frequencies[i] = GARLAND_FREQ_NORMAL;
		break;
	  case 2:
		garland->steps_count[i] = 2;
		garland->states[i][0] = GPIO_PIN_RED;
		garland->states[i][1] = 0;
		garland->frequencies[i] = GARLAND_FREQ_FAST;
		break;
	  case 3:
		garland->steps_count[i] = 6;
		garland->states[i][0] = GPIO_PIN_GREEN;
		garland->states[i][1] = GPIO_PIN_GREEN | GPIO_PIN_YELLOW;
		garland->states[i][2] = GPIO_PIN_GREEN;
		garland->states[i][3] = GPIO_PIN_GREEN | GPIO_PIN_RED;
		garland->states[i][4] = GPIO_PIN_GREEN;
		garland->states[i][5] = 0;
		garland->frequencies[i] = 2 * GARLAND_FREQ_NORMAL;
		break;
	  default:
		break;
    }
  }
}

void Garland_SetMode(GarlandState_t *garland, uint8_t mode) {
  if (garland && mode < GARLAND_TOTAL_COUNT) {
	  Garland_StateActivate(0);
	  garland->mode = mode;
  }
}

uint8_t Garland_GetMode(GarlandState_t *garland) {
  if (!garland) return 0xFF;
  return garland->mode;
}

void Garland_UpdateStep(GarlandState_t *garland) {
  if (!garland) return;

  uint8_t mode = garland->mode;
  if (garland->steps_count[garland->mode] == 0) return;

  uint32_t now = HAL_GetTick();
  if (now - garland->last_ticks[mode] >= garland->frequencies[mode]) {
	garland->steps[mode]++;
	if (garland->steps[mode] >= garland->steps_count[mode]) {
	  garland->steps[mode] = 0;
	}
	Garland_StateActivate(garland->states[mode][garland->steps[mode]]);
    garland->last_ticks[mode] = now;
  }
}

void Garland_StateActivate(uint16_t state) {
	if (state & GPIO_PIN_GREEN) {
	  LED_On(GPIO_PIN_GREEN);
	} else {
	  LED_Off(GPIO_PIN_GREEN);
	}

	if (state & GPIO_PIN_YELLOW) {
	  LED_On(GPIO_PIN_YELLOW);
	} else {
	  LED_Off(GPIO_PIN_YELLOW);
	}

	if (state & GPIO_PIN_RED) {
	  LED_On(GPIO_PIN_RED);
	} else {
	  LED_Off(GPIO_PIN_RED);
	}
}

int8_t Garland_Add_Mode(GarlandState_t *garland, const uint16_t *states, uint8_t count, uint32_t freq) {
    if (!states || garland->replace_mode == 0 || count < GARLAND_MIN_STATES || count > GARLAND_MAX_STATES) {
        return -1;
    }

    garland->steps_count[garland->replace_mode] = count;
    garland->steps[garland->replace_mode] = 0;
    for (int i = 0; i < count; i++) {
        garland->states[garland->replace_mode][i] = states[i];
    }
    garland->last_ticks[garland->replace_mode] = HAL_GetTick();
    garland->frequencies[garland->replace_mode] = freq;

    int8_t id = (int8_t) garland->replace_mode;

    garland->replace_mode++;
    if (garland->replace_mode >= GARLAND_TOTAL_COUNT) {
    	garland->replace_mode = GARLAND_PREDEFINED_COUNT;
    }

    return id;
}
