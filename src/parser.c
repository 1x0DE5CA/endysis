#include "parser.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int8_t arg_table_lookup(const token_map_t* table, size_t table_size, const char* token)
{
    for (size_t i = 0; i < table_size; i++) {
        if (strcmp(token, table[i].str) == 0)
            return table[i].val;
    }
    return -1;
}

void parse_command_gpio_args(command_t* command, const char* command_tokens[])
{
    command->gpio.port_name = (port_name_t)arg_table_lookup(port_map_table, sizeof(port_map_table) / sizeof(token_map_t), command_tokens[0]);
    if (command->gpio.port_name == -1) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    if (isdigit(*command_tokens[1]))
        command->gpio.pin_number = strtol(command_tokens[1], NULL, 10);

    command->gpio.state = (state_t)arg_table_lookup(state_map_table, sizeof(state_map_table) / sizeof(token_map_t), command_tokens[2]);
    if (command->gpio.state == -1) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
}

command_t parse_input(const char* input_string)
{
    command_t command;
    command_rule_t command_rule;
    char command_str[MAX_COMMAND_LENGTH];    
    strcpy(command_str, input_string);
    char* token = strtok(command_str, " ");
    command.type = (command_type_t)arg_table_lookup(command_map_table, sizeof(command_map_table) / sizeof(token_map_t), token);
    if (command.type == -1)
        return (command_t) {.type=COMMAND_ERROR_COMMAND_NOT_FOUND};
    else {
        for (int i = 0; i < NUM_COMMANDS; i++) {
            if (command.type == command_rules[i].type) {
                command_rule = command_rules[i];
                break;
            }
        }
    }

    const char* command_tokens[MAX_COMMAND_ARGS];
    int num_tokens = 0;
    token = strtok(NULL, " ");
    for (; token; num_tokens++) {
        command_tokens[num_tokens] = token;
        token = strtok(NULL, " ");        
    }
    if (num_tokens != command_rule.num_args) {          
        command.type = num_tokens > command_rule.num_args
                           ? COMMAND_ERROR_TOO_MANY_ARGUMENTS
                           : COMMAND_ERROR_TOO_FEW_ARGUMENTS;
        return command;
    }
    command_rule.arg_parse_handler(&command, command_tokens);
    return command;
}
