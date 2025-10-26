#pragma once

#include "command_defs.h"

#include <stdint.h>
#include <stddef.h>

typedef struct {
    const char* str;
    int8_t val;
} token_map_t;

command_t parse_input(const char*);
void parse_command_gpio_args(command_t*, const char*[]);
uint8_t lookup_token(const token_map_t*, size_t, const char*);
const command_descriptor_t* lookup_command_descriptor(command_type_t);

static const command_descriptor_t command_descriptors[NUM_COMMANDS] = {
    {.type = COMMAND_GPIO,
     .num_args = 3,
     .args_parse_handler = parse_command_gpio_args,}
};

static const token_map_t parser_command_name_map[] = {
    {"gpio", (uint8_t)COMMAND_GPIO},
};

static const token_map_t parser_port_name_map[] = {
    {"A", (uint8_t)PORT_A},
};

static const token_map_t parser_pin_number_map[] = {
    {"1", (uint8_t)PIN_1},
};

static const token_map_t parser_state_map[] = {
    {"high", (uint8_t)STATE_HIGH},
    {"low", (uint8_t)STATE_LOW}
};
