/*
 * keyboard_driver.h
 *
 *  Created on: Nov 29, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef INC_KEYBOARD_DRIVER_H_
#define INC_KEYBOARD_DRIVER_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

#define KB_I2C_ADDRESS 0xE2
#define KB_I2C_READ_ADDRESS ((KB_I2C_ADDRESS) | 1)
#define KB_I2C_WRITE_ADDRESS ((KB_I2C_ADDRESS) & ~1)

#define KB_INPUT_REG 0x0
#define KB_OUTPUT_REG 0x1
#define KB_INVERSION_REG 0x2
#define KB_CONFIG_REG 0x3
#define KB_DEBOUNCE_TIME 50

#define KB_ROWS 4
#define KB_COLUMNS 3
#define KB_KEYS (KB_ROWS * KB_COLUMNS)

typedef enum {
	KEYBOARD_READ,
	KEYBOARD_WRITE
} Keyboard_Mode;

typedef struct {
	I2C_HandleTypeDef *i2c;
    bool keys[KB_KEYS];
    bool overflow;
    bool stableKeys[KB_KEYS];
    uint32_t lastMod;
    uint8_t rowIdx;
    uint8_t rowData;
    Keyboard_Mode mode;
} Keyboard_DriverState_t;

extern Keyboard_DriverState_t keyboard_state;

void Keyboard_Init(I2C_HandleTypeDef *i2c);
void Keyboard_MapRow(void);
void Keyboard_Step(void);
uint8_t Keyboard_GetActiveKey(void);


#endif /* INC_KEYBOARD_DRIVER_H_ */
