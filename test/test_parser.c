#include "parser.h"

#include <unity.h>

void setUp(void) {}

void tearDown(void) {}

/*****************************************
*           PARSE_INPUT TESTS            *
*****************************************/

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_GPIO, actual.type);
}

void test_parse_input_CommandDEADBEEF_ReturnsCommandTypeErrorCommandNotFound(void)
{
    const char* input_string = "deadbeef";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_COMMAND_NOT_FOUND, actual.type);
}

void test_parse_input_CommandGPIO_ReturnsCommandTypeErrorTooFewArguments(void)
{
    const char* input_string = "gpio";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_TOO_FEW_ARGUMENTS, actual.type);
}

void test_parse_input_CommandGPIO_PortA_PortB_Pin1_Pin2_StateHigh_ReturnsCommandTypeErrorTooManyArguments(void)
{
    const char* input_string = "gpio A B 1 2 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_TOO_MANY_ARGUMENTS, actual.type);
}

/*****************************************
*     PARSE_COMMAND_GPIO_ARGS TESTS      *
*****************************************/

void test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPortA(void)
{
    const char* command_tokens[] = {"A", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(PORT_A, command.gpio.port_name);
}

void test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPin1(void)
{
    const char* command_tokens[] = {"A", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(1, command.gpio.pin_number);
}

void test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsStateHigh(void)
{
    const char* command_tokens[] = {"A", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(STATE_HIGH, command.gpio.state);
}

void test_parse_command_gpio_args_PortA_Pin1_StateLow_ReturnsStateLow(void)
{
    const char* command_tokens[] = {"A", "1", "low"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(STATE_LOW, command.gpio.state);
}

void test_parse_command_gpio_args_PortA_Pin1_StateDead_ReturnsCommandErrorInvalidArgument(void)
{
    const char* command_tokens[] = {"A", "1", "dead"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_INVALID_ARGUMENT, command.type);
}

void test_parse_command_gpio_args_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument(void)
{
    const char* command_tokens[] = {"Q", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_INVALID_ARGUMENT, command.type);
}

/*****************************************
*           PARSE_PORT TESTS             *
*****************************************/

void test_parse_port_TokenA_ReturnsPortA(void)
{
    const char* token = "A";
    port_name_t actual = parse_port(token);
    TEST_ASSERT_EQUAL(PORT_A, actual);
}

void test_parse_port_TokenQ_ReturnsErrorNoSuchPort(void)
{
    const char* token = "Q";
    port_name_t actual = parse_port(token);
    TEST_ASSERT_EQUAL(PORT_ERROR_NO_SUCH_PORT, actual);
}

/*****************************************
*               MAIN                     *
*****************************************/

int main(void)
{
    UNITY_BEGIN();
    // parse_input tests
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO);
    RUN_TEST(test_parse_input_CommandGPIO_ReturnsCommandTypeErrorTooFewArguments);
    RUN_TEST(test_parse_input_CommandGPIO_PortA_PortB_Pin1_Pin2_StateHigh_ReturnsCommandTypeErrorTooManyArguments);
    // parse_command_gpio_args
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPortA);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPin1);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsStateHigh);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateLow_ReturnsStateLow);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateDead_ReturnsCommandErrorInvalidArgument);
    RUN_TEST(test_parse_command_gpio_args_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument);
    // parse_port tests
    RUN_TEST(test_parse_port_TokenA_ReturnsPortA);
    RUN_TEST(test_parse_port_TokenQ_ReturnsErrorNoSuchPort);
    return UNITY_END();
}
