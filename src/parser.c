#include "parser.h"

#include <string.h>

uint8_t lookup_arg_map(const token_map_t* table, size_t table_size,
                         const char* token)
{
    for (size_t i = 0; i < table_size; i++)
        if (strcmp(token, table[i].str) == 0) return table[i].val;
    return 0;
}

const command_rule_t* lookup_command_rule(command_type_t type)
{
    for (int i = 0; i < NUM_COMMANDS; i++) {
        if (type == command_rules[i].type) {
            return &command_rules[i];
        }
    }
    return NULL;
}

void parse_command_gpio_args(command_t* command, const char* command_tokens[])
{
    command->gpio.port_name = (port_name_t) lookup_arg_map(
        parser_port_name_map,
        sizeof(parser_port_name_map) / sizeof(token_map_t), command_tokens[0]);
    if (!command->gpio.port_name) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    command->gpio.pin_number = (pin_number_t) lookup_arg_map(
        parser_pin_number_map,
        sizeof(parser_pin_number_map) / sizeof(token_map_t), command_tokens[1]);
    if (!command->gpio.pin_number) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    command->gpio.state = (state_t) lookup_arg_map(
        parser_state_map, sizeof(parser_state_map) / sizeof(token_map_t),
        command_tokens[2]);
    if (!command->gpio.state) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
}

command_t parse_input(const char* input_string)
{
    command_t             command      = {0};
    const command_rule_t* command_rule = {0};
    int                   num_tokens   = 0;
    char                  command_str[MAX_COMMAND_LENGTH];
    strcpy(command_str, input_string);
    const char*           command_tokens[MAX_COMMAND_ARGS];
    char*                 token = strtok(command_str, " ");
    while (token) {
        if (!command.type) {
            command.type = (command_type_t) lookup_arg_map(
                parser_command_name_map,
                sizeof(parser_command_name_map) / sizeof(token_map_t), token);
            if (!command.type)
                return (command_t) {.type = COMMAND_ERROR_COMMAND_NOT_FOUND};
            command_rule = lookup_command_rule(command.type);
            if (!command_rule)
                return (command_t) {.type = COMMAND_INTERNAL_ERROR};
        } else {
            command_tokens[num_tokens++] = token;
        }
        token = strtok(NULL, " ");
        if (!token && num_tokens != command_rule->num_args) {
            command.type = num_tokens > command_rule->num_args
                               ? COMMAND_ERROR_TOO_MANY_ARGUMENTS
                               : COMMAND_ERROR_TOO_FEW_ARGUMENTS;
            return command;
        }
    }
    command_rule->args_parse_handler(&command, command_tokens);
    return command;
}
