#pragma once

#include "command_defs.h"

#include <stdint.h>
#include <stddef.h>

void parse_command_gpio_args(command_t*, const char*[]);

static const command_rule_t command_rules[NUM_COMMANDS] = {
    {.name = "gpio",
     .type = COMMAND_GPIO,
     .num_args = 3,
     .arg_parse_handler = parse_command_gpio_args,}
};

typedef struct {
    const char* str;
    int8_t val;
} token_map_t;

static const token_map_t command_map_table[] = {
    {"gpio", (int8_t)COMMAND_GPIO},
};

static const token_map_t port_map_table[] = {
    {"A", (int8_t)PORT_A},
};

static const token_map_t state_map_table[] = {
    {"high", (int8_t)STATE_HIGH},
    {"low", (int8_t)STATE_LOW}
};

command_t parse_input(const char*);
int8_t arg_table_lookup(const token_map_t*, size_t, const char*);
