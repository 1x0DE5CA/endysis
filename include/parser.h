#pragma once

#include "command_defs.h"

static const command_rule_t command_rules[NUM_COMMANDS] = {
    {.name = "gpio",
     .type = COMMAND_GPIO,
     .num_args = 3,
     .command_args = {ARG_PORT, ARG_PIN, ARG_STATE}},
};

static const port_map_t port_map_table[] = {
    {"A", PORT_A},
};

command_t parse_input(const char*);
void parse_gpio_args(command_t*, const char*[]);
port_name_t parse_port(const char*);
