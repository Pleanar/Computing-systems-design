/*
 * command_parser.c
 *
 *  Created on: Nov 13, 2025
 *      Author: Daniil Arakcheev
 */

#include "command_parser.h"
#include "uart_driver.h"
#include "led_driver.h"
#include "garland_driver.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static CommandBuffer_t cmd_buffer;

static struct {
    uint8_t waiting_for_frequency;
    uint16_t pending_states[GARLAND_MAX_STATES];
    uint8_t pending_count;
} freq_input_state = {0};

void CommandParser_Init(void) {
    memset(&cmd_buffer, 0, sizeof(cmd_buffer));
    memset(&freq_input_state, 0, sizeof(freq_input_state));
}

void CommandParser_PrintPrompt(void) {
    UART_SendString("\r\n> ");
}

static uint32_t ParseFrequency(const char *str) {
    // Parse frequency: slow/normal/fast or numeric value (in ms)
    if (strncmp(str, "slow", 4) == 0) return GARLAND_FREQ_SLOW;
    if (strncmp(str, "normal", 6) == 0) return GARLAND_FREQ_NORMAL;
    if (strncmp(str, "fast", 4) == 0) return GARLAND_FREQ_FAST;

    // Try to parse as number
    uint32_t freq = (uint32_t)atoi(str);
    if (freq < 50) freq = 50;   // Minimum 50ms
    if (freq > 5000) freq = 5000; // Maximum 5s
    return freq;
}

static void ProcessNewCommand(GarlandState_t *garland, char *args) {
    // Command: new <states>
    // Example: new gryn
    
    uint16_t states[GARLAND_MAX_STATES];
    uint8_t state_count = 0;
    
    // Skip whitespace
    while (*args && isspace(*args)) args++;
    
    // Parse state characters into states array
    while (*args && state_count < GARLAND_MAX_STATES && !isspace(*args) && *args != '\r' && *args != '\n') {
        uint16_t state = 0;
        
        switch (*args) {
            case 'g': case 'G':
                state = GPIO_PIN_GREEN;
                break;
            case 'r': case 'R':
                state = GPIO_PIN_RED;
                break;
            case 'y': case 'Y':
                state = GPIO_PIN_YELLOW;
                break;
            case 'n': case 'N':
                state = 0;
                break;
            default:
                UART_SendString("Invalid state character\r\n");
                return;
        }
        
        states[state_count++] = state;
        args++;
    }
    
    // Validate count
    if (state_count < GARLAND_MIN_STATES || state_count > GARLAND_MAX_STATES) {
        UART_SendString("ERROR: Sequence must have 2-8 states\r\n");
        return;
    }
    
    // Store states and wait for frequency input
    for (int i = 0; i < state_count; i++) {
        freq_input_state.pending_states[i] = states[i];
    }
    freq_input_state.pending_count = state_count;
    freq_input_state.waiting_for_frequency = 1;

    // Ask for frequency
    UART_SendString("Enter frequency (slow/normal/fast or value in ms): ");
}

static void ProcessFrequencyInput(GarlandState_t *garland, char *line) {
    // Skip whitespace
    while (*line && isspace(*line)) line++;
    
    if (*line == '\0') {
        UART_SendString("ERROR: Frequency required\r\n");
        freq_input_state.waiting_for_frequency = 0;
        return;
    }

    uint32_t freq = ParseFrequency(line);
    
    // Add the new mode
    int8_t seq_id = Garland_Add_Mode(garland,
                                      freq_input_state.pending_states,
                                      freq_input_state.pending_count,
                                      freq);
    
    if (seq_id >= 0) {
        UART_SendString("\r\nSequence saved as ID ");
        char buf[4];
        itoa(seq_id, buf, 10);
        UART_SendString(buf);
        UART_SendString(" with frequency ");
        itoa(freq, buf, 10);
        UART_SendString(buf);
        UART_SendString("ms\r\n");
        Garland_SetMode(garland, (uint8_t)seq_id);
    } else {
        UART_SendString("\r\nERROR: Could not save sequence\r\n");
    }

    freq_input_state.waiting_for_frequency = 0;
}

static void ProcessSetCommand(GarlandState_t *garland, char *args) {
    // Commands:
    // - set <id>          - set active sequence
    // - set interrupts on/off
    
    // Skip whitespace
    while (*args && isspace(*args)) args++;
    
    // Check for interrupts command
    if (strncmp(args, "interrupts", 10) == 0) {
        args += 10;
        while (*args && isspace(*args)) args++;
        
        if (strncmp(args, "on", 2) == 0) {
            UART_SendString("Interrupts: ON\r\n");
            UART_SetMode(UART_MODE_INTERRUPT);
        } else if (strncmp(args, "off", 3) == 0) {
            UART_SendString("Interrupts: OFF\r\n");
            UART_SetMode(UART_MODE_POLLING);
        } else {
            UART_SendString("ERROR: Invalid interrupts parameter (use 'on' or 'off')\r\n");
        }
    }
    else {
        // Parse sequence number
        uint8_t seq_id = (uint8_t)atoi(args);
        if (seq_id < GARLAND_TOTAL_COUNT) {
            Garland_SetMode(garland, seq_id);
            UART_SendString("Sequence set to ");
            char buf[4];
            itoa(seq_id, buf, 10);
            UART_SendString(buf);
            UART_SendString("\r\n");
        } else {
            UART_SendString("ERROR: Invalid sequence ID (0-7)\r\n");
        }
    }
}

void CommandParser_AddChar(char c) {
    // Handle echo
    UART_SendChar(c);
    
    if (cmd_buffer.index >= CMD_BUFFER_SIZE - 1) {
        cmd_buffer.index = 0;
    }
    
    if (c == '\r' || c == '\n') {
        cmd_buffer.buffer[cmd_buffer.index] = '\0';
        cmd_buffer.complete = 1;
        UART_SendString("\r\n");
    } else if (c == 0x08 || c == 0x7F) { // Backspace or DEL
        if (cmd_buffer.index > 0) {
            cmd_buffer.index--;
            UART_SendString("\b \b");
        }
    } else if (c >= 32 && c < 127) {
        cmd_buffer.buffer[cmd_buffer.index++] = c;
    }
}

void CommandParser_ProcessLine(GarlandState_t *garland) {
    if (!cmd_buffer.complete || cmd_buffer.index == 0) {
        return;
    }
    
    char *line = cmd_buffer.buffer;
    
    // Skip leading whitespace
    while (*line && isspace(*line)) line++;
    
    // Check if we're waiting for frequency input
    if (freq_input_state.waiting_for_frequency) {
        ProcessFrequencyInput(garland, line);
    } else {
        // Parse and execute command
        if (strncmp(line, "new", 3) == 0) {
            ProcessNewCommand(garland, line + 3);
        } else if (strncmp(line, "set", 3) == 0) {
            ProcessSetCommand(garland, line + 3);
        } else if (line[0] != '\0') {
            UART_SendString("Unknown command. Available:\r\n");
            UART_SendString("  new <states>\r\n");
            UART_SendString("  set <id>\r\n");
            UART_SendString("  set interrupts on/off\r\n");
        }
    }
    
    // Reset buffer
    cmd_buffer.index = 0;
    cmd_buffer.complete = 0;

    // Print prompt only if not waiting for frequency
    if (!freq_input_state.waiting_for_frequency) {
        CommandParser_PrintPrompt();
    }
}
