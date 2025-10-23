#pragma once

#define MAX_COMMAND_LENGTH 128
#define MAX_COMMAND_ARGS 8
#define NUM_COMMANDS 1

typedef enum {
    COMMAND_GPIO,
    // Errors
    COMMAND_ERROR_COMMAND_NOT_FOUND,
    COMMAND_ERROR_TOO_FEW_ARGUMENTS,
    COMMAND_ERROR_TOO_MANY_ARGUMENTS,
    COMMAND_ERROR_INVALID_ARGUMENT,
} command_type_t;

typedef enum {
    PORT_A,
    // Errors
    PORT_ERROR_NO_SUCH_PORT,
} port_name_t;

typedef enum {
    STATE_HIGH,
    STATE_LOW
} state_t;

typedef struct {
    port_name_t port_name;
    int pin_number;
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
    const char* name;
    command_type_t type;
    int num_args;
    command_args_parse_handler_t arg_parse_handler;
} command_rule_t;

typedef struct {
    const char* str;
    port_name_t val;  
} port_map_t;
