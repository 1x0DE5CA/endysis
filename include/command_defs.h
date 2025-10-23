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
} state_t;

typedef enum {
    ARG_PORT,
    ARG_PIN,
    ARG_STATE,
} command_arg_t;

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

typedef struct {
    const char *name;
    command_type_t type;
    int num_args;
    command_arg_t command_args[MAX_COMMAND_ARGS];
} command_rule_t;

typedef struct {
    const char *str;
    port_name_t val;  
} port_map_t;
