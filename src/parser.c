#include "parser.h"

#include <string.h>

uint8_t lookup_token(const token_map_t* map, size_t map_size,
                         const char* token)
{
    for (size_t i = 0; i < map_size; i++)
        if (strcmp(token, map[i].str) == 0) return map[i].val;
    return 0;
}

const command_descriptor_t* lookup_command_descriptor(command_type_t type)
{
    for (int i = 0; i < NUM_COMMANDS; i++) {
        if (type == command_descriptors[i].type) {
            return &command_descriptors[i];
        }
    }
    return NULL;
}

void parse_command_gpio_args(command_t* command, const char* command_tokens[])
{
    command->gpio.port_name = (port_name_t) lookup_token(
        parser_port_name_map,
        sizeof(parser_port_name_map) / sizeof(token_map_t), command_tokens[0]);
    if (!command->gpio.port_name) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    command->gpio.pin_number = (pin_number_t) lookup_token(
        parser_pin_number_map,
        sizeof(parser_pin_number_map) / sizeof(token_map_t), command_tokens[1]);
    if (!command->gpio.pin_number) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
    command->gpio.state = (state_t) lookup_token(
        parser_state_map, sizeof(parser_state_map) / sizeof(token_map_t),
        command_tokens[2]);
    if (!command->gpio.state) {
        command->type = COMMAND_ERROR_INVALID_ARGUMENT;
        return;
    }
}

command_t parse_input(const char* input_string)
{
    command_t                   command            = {0};
    const command_descriptor_t* command_descriptor = NULL;
    int                         num_tokens         = 0;
    const char*                 command_tokens[MAX_COMMAND_ARGS];
    char                        command_str[MAX_COMMAND_LENGTH];
    if (strlen(input_string) > MAX_COMMAND_LENGTH)
        return (command_t) {.type = COMMAND_ERROR_TOO_LONG};
    strncpy(command_str, input_string, MAX_COMMAND_LENGTH);
    // Ensure that the string is null-terminated
    command_str[MAX_COMMAND_LENGTH - 1] = '\0';
    char* token = strtok(command_str, " ");
    while (token) {
        if (!command.type) {
            command.type = (command_type_t) lookup_token(
                parser_command_name_map,
                sizeof(parser_command_name_map) / sizeof(token_map_t), token);
            if (!command.type)
                return (command_t) {.type = COMMAND_ERROR_COMMAND_NOT_FOUND};
            command_descriptor = lookup_command_descriptor(command.type);
            if (command_descriptor == NULL)
                return (command_t) {.type = COMMAND_ERROR_INTERNAL_ERROR};
        } else {
            if (num_tokens > command_descriptor->num_args)
                return (command_t) {.type = COMMAND_ERROR_TOO_MANY_ARGUMENTS};
            command_tokens[num_tokens++] = token;
        }
        token = strtok(NULL, " ");
        if (!token && num_tokens < command_descriptor->num_args)
            return (command_t) {.type = COMMAND_ERROR_TOO_FEW_ARGUMENTS};
    }
    if (command_descriptor == NULL)
        return (command_t) {.type = COMMAND_ERROR_INTERNAL_ERROR};
    command_descriptor->args_parse_handler(&command, command_tokens);
    return command;
}
