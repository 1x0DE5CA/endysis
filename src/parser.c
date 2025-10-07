#include "parser.h"
#include "command_defs.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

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
                    case ARG_PORT:
                        if (strcmp(token, "A") == 0)
                            command.gpio.port_name = PORT_A;
                        else {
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
