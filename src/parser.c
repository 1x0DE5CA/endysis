#include "parser.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define ARRAY_SIZE(array) \
    (sizeof(array) / sizeof(array[0]))

port_name_t parse_port(const char* token)
{
    for (size_t i = 0; i < ARRAY_SIZE(port_map_table); i++) {
        if (strcmp(token, port_map_table[i].str) == 0)
            return port_map_table[i].val;
    }
    return PORT_ERROR_NO_SUCH_PORT;
}

void parse_command_gpio_args(command_t* command, const char* command_tokens[])
{
    command->gpio.port_name = parse_port(command_tokens[0]);
    if (command->gpio.port_name == PORT_ERROR_NO_SUCH_PORT) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    if (isdigit(*command_tokens[1]))
        command->gpio.pin_number = strtol(command_tokens[1], NULL, 10);

    if (strcmp(command_tokens[2], "high") == 0)
        command->gpio.state = STATE_HIGH;
    else if (strcmp(command_tokens[2], "low") == 0)
        command->gpio.state = STATE_LOW;
    else {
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
    for (int i = 0; i < NUM_COMMANDS; i++) {
        if (strcmp(token, command_rules[i].name) == 0) {
            command.type = command_rules[i].type;
            command_rule = command_rules[i];
            break;
        }
        return (command_t) {.type=COMMAND_ERROR_COMMAND_NOT_FOUND};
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
