#include "executor.h"
#include "hal.h"

void executor_execute_command(const command_t* command)
{
    if (command->type == COMMAND_GPIO) {
        hal_gpio_set_state(command->gpio.port_name, command->gpio.pin_number, command->gpio.state);
    }
}