/*
 * garland_driver.h
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_GARLAND_DRIVER_H_
#define SRC_GARLAND_DRIVER_H_

#include <stdint.h>

#define GARLAND_MODES_COUNT 4

typedef void (*UpdateFunc_t)(uint8_t *step);

typedef struct {
  uint8_t mode;
  uint8_t steps[GARLAND_MODES_COUNT];
  UpdateFunc_t updates[GARLAND_MODES_COUNT];
  uint32_t lastTicks[GARLAND_MODES_COUNT];
  uint32_t blinkIntervals[GARLAND_MODES_COUNT];
} GarlandState_t;

extern GarlandState_t garland;

void Garland_Init(GarlandState_t *garland);
void Garland_SetMode(GarlandState_t *garland, uint8_t mode);
void Garland_Update(GarlandState_t *garland);
uint8_t Garland_GetMode(GarlandState_t *garland);

void Garland_Mode_Reset(void);

void Garland_Mode0_Update(uint8_t *step);
void Garland_Mode1_Update(uint8_t *step);
void Garland_Mode2_Update(uint8_t *step);
void Garland_Mode3_Update(uint8_t *step);

#endif /* SRC_GARLAND_DRIVER_H_ */
