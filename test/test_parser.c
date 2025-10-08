#include "parser.h"
#include "unity_internals.h"

#include <unity.h>

void setUp(void) {}

void tearDown(void) {}

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_GPIO, actual.type);
}

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsPortA(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(PORT_A, actual.gpio.port_name);
}

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsPin1(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(1, actual.gpio.pin_number);
}

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsStateHigh(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(STATE_HIGH, actual.gpio.state);
}

void test_parse_input_CommandGPIO_ReturnsCommandTypeErrorTooFewArguments(void)
{
    const char* input_string = "gpio";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_TOO_FEW_ARGUMENTS, actual.type);
}

void test_parse_input_CommandGPIO_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument(void)
{
    const char* input_string = "gpio Q 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_INVALID_ARGUMENT, actual.type);
}

void test_parse_port_TokenA_ReturnsPortA(void)
{
    const char* token = "A";
    port_name_t actual = parse_port(token);
    TEST_ASSERT_EQUAL(PORT_A, actual);
}    

int main(void)
{
    UNITY_BEGIN();
    // parse_input tests
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO);
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsPortA);
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsPin1);
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsStateHigh);
    RUN_TEST(test_parse_input_CommandGPIO_ReturnsCommandTypeErrorTooFewArguments);
    RUN_TEST(test_parse_input_CommandGPIO_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument);
    // parse_port tests
    RUN_TEST(test_parse_port_TokenA_ReturnsPortA);
    return UNITY_END();
}
