#include "parser.h"
#include "command_defs.h"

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

command_t parse_input(const char* input_string)
{
    command_t command;
    char command_str[MAX_COMMAND_LENGTH];
    strcpy(command_str, input_string);
    char* token = strtok(command_str, " ");
    for (int i = 0; i < NUM_COMMANDS; i++) {
        if (strcmp(token, command_rules[i].name) == 0) {
            command.type = command_rules[i].type;
            command_rule_t command_rule = command_rules[i];
            for (int j = 0; j < command_rule.num_args; j++) {
                token = strtok(NULL, " ");
                if (!token) {
                    command.type = COMMAND_ERROR_TOO_FEW_ARGUMENTS;
                    return command;
                }
                switch (command_rule.command_args[j]) {
                    case ARG_PORT :
                        command.gpio.port_name = parse_port(token);
                        if (command.gpio.port_name == PORT_ERROR_NO_SUCH_PORT) {
                            command.type = COMMAND_ERROR_INVALID_ARGUMENT;
                            return command;                            
                        }
                        break;
                    case ARG_PIN:
                        if (isdigit(*token))
                          command.gpio.pin_number = strtol(token, NULL, 10);
                        break;
                    case ARG_STATE :
                        if (strcmp(token, "high") == 0)
                          command.gpio.state = STATE_HIGH;
                        break;                        
                }
            }
        }
    }
    return command;
}
