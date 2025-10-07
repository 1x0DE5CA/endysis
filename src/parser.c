#include "parser.h"

#include <string.h>
#include <stdlib.h>
#include <ctype.h>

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
        } else if (isdigit(*token)) {
            command.gpio.pin_number = atoi(token);
        } else if (strcmp(token, "high") == 0) {
            command.gpio.state = STATE_HIGH;
        }
        token = strtok(NULL, " ");
    }
    return command;
}
