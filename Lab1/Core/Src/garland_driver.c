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
  memset(garland->steps, 0, sizeof(garland->steps));
  memset(garland->lastTicks, 0, sizeof(garland->lastTicks));
  for (int i = 0; i < GARLAND_MODES_COUNT; i++) {
    switch (i) {
	  case 0:
		garland->updates[i] = Garland_Mode0_Update;
		garland->blinkIntervals[i] = 500;
		break;
	  case 1:
		garland->updates[i] = Garland_Mode1_Update;
		garland->blinkIntervals[i] = 300;
		break;
	  case 2:
		garland->updates[i] = Garland_Mode2_Update;
		garland->blinkIntervals[i] = 100;
		break;
	  case 3:
		garland->updates[i] = Garland_Mode3_Update;
		garland->blinkIntervals[i] = 700;
		break;
	  default:
		garland->updates[i] = Garland_Mode0_Update;
		garland->blinkIntervals[i] = 500;
		break;
    }
  }
}

void Garland_SetMode(GarlandState_t *garland, uint8_t mode) {
  if (garland) {
	  Garland_Mode_Reset();
	  garland->mode = mode % GARLAND_MODES_COUNT;
  }
}

uint8_t Garland_GetMode(GarlandState_t *garland) {
  if (!garland) return 0xFF;
  return garland->mode;
}

void Garland_Update(GarlandState_t *garland) {
  uint8_t mode = garland->mode;
  uint32_t now = HAL_GetTick();
  if (now - garland->lastTicks[mode] > garland->blinkIntervals[mode]) {
    garland->updates[mode](&garland->steps[mode]);
    garland->lastTicks[mode] = now;
  }
}

void Garland_Mode_Reset(void) {
  LED_Off(GPIO_PIN_GREEN);
  LED_Off(GPIO_PIN_YELLOW);
  LED_Off(GPIO_PIN_RED);
}

void Garland_Mode0_Update(uint8_t *step) {
  if ((*step) % 2 == 0) {
	LED_On(GPIO_PIN_GREEN);
	(*step)++;
  } else {
	LED_Off(GPIO_PIN_GREEN);
	(*step) = 0;
  }
}

void Garland_Mode1_Update(uint8_t *step) {
  if ((*step) % 2 == 0) {
	LED_On(GPIO_PIN_YELLOW);
	(*step)++;
  } else {
	LED_Off(GPIO_PIN_YELLOW);
	(*step) = 0;
  }
}

void Garland_Mode2_Update(uint8_t *step) {
  if ((*step) % 2 == 0) {
	LED_On(GPIO_PIN_RED);
	(*step)++;
  } else {
	LED_Off(GPIO_PIN_RED);
	(*step) = 0;
  }
}

void Garland_Mode3_Update(uint8_t *step) {
  switch ((*step) % 6) {
	case 0:
	  LED_On(GPIO_PIN_GREEN);
	  (*step)++;
	  break;
	case 1:
	  LED_On(GPIO_PIN_GREEN);
	  LED_On(GPIO_PIN_YELLOW);
	  (*step)++;
	  break;
	case 2:
	  LED_On(GPIO_PIN_GREEN);
	  LED_Off(GPIO_PIN_YELLOW);
	  (*step)++;
	  break;
	case 3:
	  LED_On(GPIO_PIN_GREEN);
	  LED_On(GPIO_PIN_RED);
	  (*step)++;
	  break;
	case 4:
	  LED_On(GPIO_PIN_GREEN);
	  LED_Off(GPIO_PIN_RED);
	  (*step)++;
	  break;
	case 5:
	  LED_Off(GPIO_PIN_GREEN);
	  (*step) = 0;
	  break;
  }
}
