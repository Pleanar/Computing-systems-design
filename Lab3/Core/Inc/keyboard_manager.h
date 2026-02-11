/*
 * keyboard_manager.h
 *
 *  Created on: Nov 29, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef INC_KEYBOARD_MANAGER_H_
#define INC_KEYBOARD_MANAGER_H_

#include "led_driver.h"
#include <stdint.h>

#define KBM_ROWS 4
#define KBM_COLUMNS 3
#define KBM_KEYS (KBM_ROWS * KBM_COLUMNS)

#define KBM_MODE_ROWS 3
#define KBM_MODE_COLUMNS 3
#define KBM_MODES (KBM_MODE_ROWS * KBM_MODE_COLUMNS)

typedef enum {
	KEYBOARD_MANAGER_NORMAL,
	KEYBOARD_MANAGER_CONFIG
} KeyboardManager_State_t;

typedef struct {
	LED_Color_t color;
	uint16_t brightness;
} Keyboard_Manager_KeyMode_t;

typedef struct {
	Keyboard_Manager_KeyMode_t keyModes[KBM_MODES];
	KeyboardManager_State_t mode;
} Keyboard_Manager_t;

extern Keyboard_Manager_t keyboard_manager;

void KeyboardManager_Init(void);
KeyboardManager_State_t KeyboardManager_GetState(void);
void KeyboardManager_SetState(KeyboardManager_State_t state);
void KeyboardManager_Process(uint8_t key);

#endif /* INC_KEYBOARD_MANAGER_H_ */
