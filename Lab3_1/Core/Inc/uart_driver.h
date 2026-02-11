/*
 * uart_driver.h
 *
 *  Created on: Nov 13, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_UART_DRIVER_H_
#define SRC_UART_DRIVER_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

#define UART_RX_BUFFER_SIZE 256
#define UART_TX_BUFFER_SIZE 256

typedef enum {
    UART_MODE_POLLING,
    UART_MODE_INTERRUPT
} UART_Mode_t;

typedef struct {
    UART_HandleTypeDef *huart;
    uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
    uint8_t tx_buffer[UART_TX_BUFFER_SIZE];
    uint16_t rx_head;
    uint16_t rx_tail;
    uint16_t tx_head;
    uint16_t tx_tail;
    UART_Mode_t mode;
    uint8_t rx_data;
} UART_DriverState_t;

extern UART_DriverState_t uart_state;

void UART_Init(UART_HandleTypeDef *huart, UART_Mode_t mode);
void UART_SendChar(char c);
void UART_SendString(const char *str);
int32_t UART_ReceiveChar_Nonblocking(void);
void UART_SetMode(UART_Mode_t mode);
void UART_RxCallback(void);
void UART_TxCallback(void);

#endif /* SRC_UART_DRIVER_H_ */
