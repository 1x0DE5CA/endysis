#include "parser.h"

#include <unity.h>

void setUp(void) {}

void tearDown(void) {}

void test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO(void)
{
    const char* input_string = "gpio A 1 high";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_GPIO, actual.type);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_parse_input_CommandGPIO_PortA_Pin1_StateHigh_ReturnsCommandTypeGPIO);
    return UNITY_END();
}
