#include "mock_hal.h"
#include "executor.h"
#include "command_defs.h"

#include <unity.h>

void setUp(void) {}

void tearDown(void)
{
    mock_hal_Verify();
    mock_hal_Destroy();
}

void test_executor_execute_command_CommandGPIO_PortA_Pin1_StateHigh_CallsHalGpioSetState(void)
{
    command_t cmd = {
        .type = COMMAND_GPIO,
        .gpio = {
            .port_name = (port_name_t) 1,
            .pin_number = (pin_number_t) 1,
            .state = (state_t) 1
        }
    };
    hal_gpio_set_state_Expect(cmd.gpio.port_name, cmd.gpio.pin_number, cmd.gpio.state);
    executor_execute_command(&cmd);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_executor_execute_command_CommandGPIO_PortA_Pin1_StateHigh_CallsHalGpioSetState);
    return UNITY_END();
}