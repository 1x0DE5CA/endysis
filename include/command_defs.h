#pragma once

typedef enum {
    COMMAND_GPIO,
} command_type_t;

typedef enum {
    PORT_A,
} port_name_t;

typedef struct {
    port_name_t port_name;
    int pin_number;
} gpio_command_t;

typedef struct {
    command_type_t type;
    union {
        gpio_command_t gpio;
    };
} command_t;
