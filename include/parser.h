#pragma once

#include "command_defs.h"

void parse_command_gpio_args(command_t*, const char*[]);

static const command_rule_t command_rules[NUM_COMMANDS] = {
    {.name = "gpio",
     .type = COMMAND_GPIO,
     .num_args = 3,
     .arg_parse_handler = parse_command_gpio_args,}
};

static const port_map_t port_map_table[] = {
    {"A", PORT_A},
};

command_t parse_input(const char*);
port_name_t parse_port(const char*);
