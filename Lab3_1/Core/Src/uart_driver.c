/*
 * uart_driver.c
 *
 *  Created on: Nov 13, 2025
 *      Author: Daniil Arakcheev
 */

#include "uart_driver.h"
#include <string.h>

UART_DriverState_t uart_state = {0};

void UART_Init(UART_HandleTypeDef *huart, UART_Mode_t mode) {
    if (!huart) return;
    
    uart_state.huart = huart;
    uart_state.mode = mode;
    uart_state.rx_head = 0;
    uart_state.rx_tail = 0;
    uart_state.tx_head = 0;
    uart_state.tx_tail = 0;
    
    if (mode == UART_MODE_INTERRUPT) {
        HAL_UART_Receive_IT(huart, &uart_state.rx_data, 1);
    }
}

void UART_SendChar(char c) {
    if (!uart_state.huart) return;
    
    if (uart_state.mode == UART_MODE_POLLING) {
        HAL_UART_Transmit(uart_state.huart, (uint8_t *)&c, 1, HAL_MAX_DELAY);
    } else {
        uint16_t next_head = (uart_state.tx_head + 1) % UART_TX_BUFFER_SIZE;
        if (next_head != uart_state.tx_tail) {
            uart_state.tx_buffer[uart_state.tx_head] = (uint8_t)c;
            uart_state.tx_head = next_head;
            HAL_UART_Transmit_IT(uart_state.huart, &uart_state.tx_buffer[uart_state.tx_tail], 1);
        }
    }
}

void UART_SendString(const char *str) {
    if (!str) return;
    while (*str) {
        UART_SendChar(*str++);
    }
}

int32_t UART_ReceiveChar_Nonblocking(void) {
	if (uart_state.mode == UART_MODE_POLLING) {
		if (__HAL_UART_GET_FLAG(uart_state.huart, UART_FLAG_RXNE)) {
			uint8_t data = (uint8_t)(uart_state.huart->Instance->DR & 0xFF);
			return (int32_t)data;
		}
		return -1;
	} else {
		if (uart_state.rx_head == uart_state.rx_tail) {
			return -1;
		}

		uint8_t c = uart_state.rx_buffer[uart_state.rx_tail];
		uart_state.rx_tail = (uart_state.rx_tail + 1) % UART_RX_BUFFER_SIZE;
		return (int32_t)c;
	}
}

void UART_SetMode(UART_Mode_t mode) {
    if (uart_state.mode == mode) return;
    
    if (mode == UART_MODE_POLLING) {
        HAL_UART_AbortReceive_IT(uart_state.huart);
        uart_state.mode = UART_MODE_POLLING;
    } else {
        uart_state.mode = UART_MODE_INTERRUPT;
        HAL_UART_Receive_IT(uart_state.huart, &uart_state.rx_data, 1);
    }
}

void UART_RxCallback(void) {
    uint16_t next_head = (uart_state.rx_head + 1) % UART_RX_BUFFER_SIZE;
    if (next_head != uart_state.rx_tail) {
        uart_state.rx_buffer[uart_state.rx_head] = uart_state.rx_data;
        uart_state.rx_head = next_head;
    }
    HAL_UART_Receive_IT(uart_state.huart, &uart_state.rx_data, 1);
}

void UART_TxCallback(void) {
    uart_state.tx_tail = (uart_state.tx_tail + 1) % UART_TX_BUFFER_SIZE;
    if (uart_state.tx_tail != uart_state.tx_head) {
        HAL_UART_Transmit_IT(uart_state.huart, &uart_state.tx_buffer[uart_state.tx_tail], 1);
    }
}
