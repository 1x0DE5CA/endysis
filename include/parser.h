#pragma once

#include "command_defs.h"

static const command_rule_t command_rules[NUM_COMMANDS] = {
    {.name = "gpio",
     .type = COMMAND_GPIO,
     .num_args = 3,
     .command_args = {ARG_PORT, ARG_PIN, ARG_STATE}},
};

command_t parse_input(const char*);
