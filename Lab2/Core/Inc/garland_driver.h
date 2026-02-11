/*
 * garland_driver.h
 *
 *  Created on: Oct 2, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_GARLAND_DRIVER_H_
#define SRC_GARLAND_DRIVER_H_

#include <stdint.h>

#define GARLAND_PREDEFINED_COUNT 4
#define GARLAND_CUSTOM_COUNT     4
#define GARLAND_TOTAL_COUNT      (GARLAND_PREDEFINED_COUNT + GARLAND_CUSTOM_COUNT)
#define GARLAND_MAX_STATES       8
#define GARLAND_MIN_STATES       2

typedef enum {
    GARLAND_FREQ_SLOW   = 500,
    GARLAND_FREQ_NORMAL = 300,
    GARLAND_FREQ_FAST   = 100
} GarlandStandardFrequency_t;

typedef struct {
  uint8_t mode;
  uint8_t replace_mode;
  uint8_t steps_count[GARLAND_TOTAL_COUNT];
  uint8_t steps[GARLAND_TOTAL_COUNT];
  uint16_t states[GARLAND_TOTAL_COUNT][GARLAND_MAX_STATES];
  uint32_t last_ticks[GARLAND_TOTAL_COUNT];
  uint32_t frequencies[GARLAND_TOTAL_COUNT];
} GarlandState_t;

extern GarlandState_t garland;

void Garland_Init(GarlandState_t *garland);
void Garland_SetMode(GarlandState_t *garland, uint8_t mode);
uint8_t Garland_GetMode(GarlandState_t *garland);
void Garland_UpdateStep(GarlandState_t *garland);
void Garland_StateActivate(uint16_t state);

int8_t Garland_Add_Mode(GarlandState_t *garland, const uint16_t *state, uint8_t count, uint32_t freq);

#endif /* SRC_GARLAND_DRIVER_H_ */
