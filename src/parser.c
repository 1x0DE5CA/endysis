#include "parser.h"
#include "command_defs.h"

#include <string.h>

command_t parse_input(const char* input_string)
{
    command_t command;
    char command_str[MAX_COMMAND_LENGTH];
    strcpy(command_str, input_string);
    char* token = strtok(command_str, " ");
    while (token) {
        if (strcmp(token, "gpio") == 0) {
            command.type = COMMAND_GPIO;
        } else if (strcmp(token, "A") == 0) {
            command.gpio.port_name = PORT_A;
        }
        token = strtok(NULL, " ");
    }
    return command;
}
