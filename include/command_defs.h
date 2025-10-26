#pragma once

#include <stdint.h>

#define MAX_COMMAND_LENGTH 128
#define MAX_COMMAND_ARGS 8
#define NUM_COMMANDS 1

typedef enum {
    COMMNAD_NONE,
    // Errors
    COMMAND_ERROR_TOO_LONG,
    COMMAND_ERROR_INTERNAL_ERROR,
    COMMAND_ERROR_COMMAND_NOT_FOUND,
    COMMAND_ERROR_TOO_FEW_ARGUMENTS,
    COMMAND_ERROR_TOO_MANY_ARGUMENTS,
    COMMAND_ERROR_INVALID_ARGUMENT,
    // Commands
    COMMAND_GPIO,
} command_type_t;

typedef enum {
    PORT_NONE,
    // Ports
    PORT_A,
} port_name_t;

typedef enum {
    PIN_NONE,
    // Pins
    PIN_1,
} pin_number_t;

typedef enum {
    STATE_NONE,
    // States
    STATE_HIGH,
    STATE_LOW
} state_t;

typedef struct {
    port_name_t port_name;
    pin_number_t pin_number;
    state_t state;
} gpio_command_t;

typedef struct {
    command_type_t type;
    union {
        gpio_command_t gpio;
    };
} command_t;

typedef void(* command_args_parse_handler_t)(command_t*, const char*[]);

typedef struct {
    command_type_t type;
    uint8_t num_args;
    command_args_parse_handler_t args_parse_handler;
} command_descriptor_t;
