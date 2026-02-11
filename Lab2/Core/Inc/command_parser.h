/*
 * command_parser.h
 *
 *  Created on: Nov 13, 2025
 *      Author: Daniil Arakcheev
 */

#ifndef SRC_COMMAND_PARSER_H_
#define SRC_COMMAND_PARSER_H_

#include <stdint.h>
#include "garland_driver.h"

#define CMD_BUFFER_SIZE 128

typedef struct {
    char buffer[CMD_BUFFER_SIZE];
    uint16_t index;
    uint8_t complete;
} CommandBuffer_t;

void CommandParser_Init(void);
void CommandParser_AddChar(char c);
void CommandParser_ProcessLine(GarlandState_t *garland);
void CommandParser_PrintPrompt(void);

#endif /* SRC_COMMAND_PARSER_H_ */
