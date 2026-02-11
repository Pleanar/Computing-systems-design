/*
 * keyboard_manager.c
 *
 *  Created on: Nov 29, 2025
 *      Author: Daniil Arakcheev
 */

#include "led_driver.h"
#include "keyboard_manager.h"
#include "uart_driver.h"
#include <stdbool.h>
#include <stdio.h>

Keyboard_Manager_t keyboard_manager;

void KeyboardManager_Init(void) {
	keyboard_manager.mode = KEYBOARD_MANAGER_NORMAL;
	UART_SendString("Initialized modes:\r\n");
	for (uint8_t i = 0; i < KBM_MODE_ROWS; i++) {
		for (uint8_t j = 0; j < KBM_MODE_COLUMNS; j++) {
			UART_SendString("Mode ");
			char buf[5];
			sprintf(buf, "%d", i * KBM_MODE_COLUMNS + j + 1);
			UART_SendString(buf);

			UART_SendString(": color - ");
			LED_Color_t color;
			switch (i) {
				case 0:
					color = LED_GREEN;
					UART_SendString("GREEN");
					break;
				case 1:
					color = LED_YELLOW;
					UART_SendString("YELLOW");
					break;
				case 2:
					color = LED_RED;
					UART_SendString("RED");
					break;
				default:
					color = LED_GREEN;
					UART_SendString("GREEN");
					break;
			}
			UART_SendString(" brightness - ");
			uint8_t brightness;
			switch (j) {
				case 0:
					brightness = 10;
					UART_SendString("10%");
					break;
				case 1:
					brightness = 40;
					UART_SendString("40%");
					break;
				case 2:
					brightness = 100;
					UART_SendString("100%");
					break;
				default:
					brightness = 0;
					UART_SendString("0%");
					break;
			}
			UART_SendString(".\r\n");
			Keyboard_Manager_KeyMode_t mode = {.color = color, .brightness = brightness};
			keyboard_manager.keyModes[i * KBM_MODE_COLUMNS + j] = mode;
		}
	}
	UART_SendString("Current mode: None.\r\n");
}

KeyboardManager_State_t KeyboardManager_GetState(void) {
	return keyboard_manager.mode;
}

void KeyboardManager_SetState(KeyboardManager_State_t state) {
	keyboard_manager.mode = state;
}

void KeyboardManager_Process(uint8_t key) {
	if (key == 0 || key > KBM_KEYS) {
		return;
	}

	if (keyboard_manager.mode == KEYBOARD_MANAGER_NORMAL) {
		switch (key) {
			case 1 ... 9: {
				Keyboard_Manager_KeyMode_t mode = keyboard_manager.keyModes[key - 1];
				LED_OffAll();
				LED_SetBrightness(mode.color, mode.brightness);

				UART_SendString("Current mode: ");

				char buf[4];
				sprintf(buf, "%d", key);
				UART_SendString(buf);

				UART_SendString(".\r\n");

				break;}
			case 10:
				LED_OffAll();
				UART_SendString("Current mode: None.\r\n");
				break;
			case 12:
				keyboard_manager.mode = KEYBOARD_MANAGER_CONFIG;
				UART_SendString("Changed to CONFIG mode.\r\n");
				break;
			case 11:
			default:
				break;
		}
	} else if (keyboard_manager.mode == KEYBOARD_MANAGER_CONFIG) {
		static bool isKeyChosen = false;
		static uint8_t modifiedKey = 0;
		static bool isColorChosen = false;
		static Keyboard_Manager_KeyMode_t modifiedMode;
		if (isKeyChosen == false) {
			switch (key) {
				case 1 ... 9:
					modifiedMode = keyboard_manager.keyModes[key - 1];
					modifiedKey = key;
					isKeyChosen = true;

					UART_SendString("Modified mode: ");

					char buf[5];
					sprintf(buf, "%d", key);

					UART_SendString(buf);

					UART_SendString(".\r\n");

					break;
				case 12:
					keyboard_manager.mode = KEYBOARD_MANAGER_NORMAL;
					UART_SendString("Changed to NORMAL mode.\r\n");
					break;
				case 10:
				case 11:
				default:
					break;
			}
		} else {
			if (isColorChosen == false) {
				switch (key) {
					case 1:
						modifiedMode.color = LED_GREEN;
						isColorChosen = true;
						UART_SendString("Changed color to GREEN.\r\n");
						break;
					case 2:
						modifiedMode.color = LED_YELLOW;
						isColorChosen = true;
						UART_SendString("Changed color to YELLOW.\r\n");
						break;
					case 3:
						modifiedMode.color = LED_RED;
						isColorChosen = true;
						UART_SendString("Changed color to RED.\r\n");
						break;
					case 12:
						isKeyChosen = false;
						UART_SendString("Changes are not applied.\r\n");
						keyboard_manager.mode = KEYBOARD_MANAGER_NORMAL;
						UART_SendString("Changed to NORMAL mode.\r\n");
						break;
					case 4 ... 11:
					default:
						break;
				}
			} else {
				switch (key) {
					case 1 ... 3:
					case 6 ... 11:
						break;
					case 4:
						if (modifiedMode.brightness >= 10) {
							modifiedMode.brightness -= 10;
							UART_SendString("Changed brightness to ");

							char buf[8];
							sprintf(buf, "%d", modifiedMode.brightness);
							UART_SendString(buf);

							UART_SendString("%.\r\n");
						}
						break;
					case 5:
						if (modifiedMode.brightness <= 90) {
							modifiedMode.brightness += 10;
							UART_SendString("Changed brightness to ");

							char buf[8];
							sprintf(buf, "%d", modifiedMode.brightness);
							UART_SendString(buf);

							UART_SendString("%.\r\n");
						}
						break;
					case 12:
						isKeyChosen = false;
						isColorChosen = false;
						keyboard_manager.keyModes[modifiedKey - 1] = modifiedMode;
						UART_SendString("Changes applied.\r\n");
						keyboard_manager.mode = KEYBOARD_MANAGER_NORMAL;
						UART_SendString("Changed to NORMAL mode.\r\n");
						break;
					default:
						break;
				}
			}
		}
	}
}
