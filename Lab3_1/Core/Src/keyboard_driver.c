/*
 * keyboard_driver.c
 *
 *  Created on: Nov 29, 2025
 *      Author: Daniil Arakcheev
 */

#include "keyboard_driver.h"
#include <string.h>

Keyboard_DriverState_t keyboard_state;

void Keyboard_Init(I2C_HandleTypeDef *i2c) {
	keyboard_state.i2c = i2c;
	memset(keyboard_state.keys, false, sizeof(keyboard_state.keys));
	keyboard_state.overflow = false;
	memset(keyboard_state.stableKeys, false, sizeof(keyboard_state.stableKeys));
	keyboard_state.lastMod = HAL_GetTick();
	keyboard_state.rowIdx = 0;
	keyboard_state.rowData = 0;
	keyboard_state.mode = KEYBOARD_WRITE;

    while (HAL_I2C_IsDeviceReady(i2c, KB_I2C_ADDRESS, 3, 1000) == HAL_BUSY) {continue;}
    uint8_t output = 0x0;
    HAL_StatusTypeDef state1 = HAL_I2C_Mem_Write(i2c, KB_I2C_WRITE_ADDRESS, KB_OUTPUT_REG, 1, &output, 1, 1000);
}

HAL_StatusTypeDef Keyboard_SelectRow(uint8_t row) {
	if (row >= KB_ROWS) return HAL_ERROR;
	uint8_t buf = ~((uint8_t) (1 << row));
	HAL_StatusTypeDef state = HAL_I2C_Mem_Write(keyboard_state.i2c, KB_I2C_WRITE_ADDRESS, KB_CONFIG_REG, 1, &buf, 1, 1000);
	return state;
}

HAL_StatusTypeDef Keyboard_ReadRow(uint8_t *data) {
	if (!data) return HAL_ERROR;
	HAL_StatusTypeDef state = HAL_I2C_Mem_Read(keyboard_state.i2c, KB_I2C_READ_ADDRESS, KB_INPUT_REG, 1, data, 1, 1000);
	return state;
}

void Keyboard_MapRow(void) {
	static uint8_t count = 0;
	uint8_t data = ~(keyboard_state.rowData >> KB_ROWS);
	for (uint8_t i = 0; i < KB_COLUMNS; i++) {
		if (data & (1 << i)) {
			if (keyboard_state.keys[keyboard_state.rowIdx * KB_COLUMNS + i] == false) {
				keyboard_state.lastMod = HAL_GetTick();
				count++;
			}
			keyboard_state.keys[keyboard_state.rowIdx * KB_COLUMNS + i] = true;
		} else {
			if (keyboard_state.keys[keyboard_state.rowIdx * KB_COLUMNS + i] == true) {
				keyboard_state.lastMod = HAL_GetTick();
				count--;
			}
			keyboard_state.keys[keyboard_state.rowIdx * KB_COLUMNS + i] = false;
		}
	}

	keyboard_state.rowIdx++;
	if (keyboard_state.rowIdx >= KB_ROWS) {
		keyboard_state.rowIdx = 0;
		if (count > 1) keyboard_state.overflow = true;
		if (count == 0) keyboard_state.overflow = false;
	}
}

void Keyboard_Step(void) {
	if (keyboard_state.mode == KEYBOARD_WRITE) {
		if (Keyboard_SelectRow(keyboard_state.rowIdx) == HAL_OK) {
			keyboard_state.mode = KEYBOARD_READ;
		}
	} else {
		if (Keyboard_ReadRow(&keyboard_state.rowData) == HAL_OK) {
			Keyboard_MapRow();
			keyboard_state.mode = KEYBOARD_WRITE;
		}
	}
}

uint8_t Keyboard_GetActiveKey(void) {
	if (HAL_GetTick() - keyboard_state.lastMod > KB_DEBOUNCE_TIME) {
		if (keyboard_state.overflow == false) memcpy(keyboard_state.stableKeys, keyboard_state.keys, sizeof(keyboard_state.keys));
		keyboard_state.lastMod = HAL_GetTick();
	}
	for (uint8_t i = 0; i < KB_KEYS; i++) {
		if (keyboard_state.stableKeys[i] == true) return i+1;
	}
	return 0;
}
