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

void test_parse_input_VeryLongInputString_ReturnsCommandErrorTooLong(void)
{
    const char* input_string =
        "VeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVe"
        "ryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryVeryLongInputString";
    command_t actual = parse_input(input_string);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_TOO_LONG, actual.type);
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

void test_parse_command_gpio_args_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument(void)
{
    const char* command_tokens[] = {"Q", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_INVALID_ARGUMENT, command.type);
}

void test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPin1(void)
{
    const char* command_tokens[] = {"A", "1", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(PIN_1, command.gpio.pin_number);
}

void test_parse_command_gpio_args_PortA_Pin666_StateHigh_ReturnsCommandErrorInvalidArgument(void)
{
    const char* command_tokens[] = {"A", "666", "high"};
    command_t command = {0};
    parse_command_gpio_args(&command, command_tokens);
    TEST_ASSERT_EQUAL(COMMAND_ERROR_INVALID_ARGUMENT, command.type);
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

/*****************************************
*         lookup_token TESTS           *
*****************************************/

void test_lookup_token_MapPortMap_MapSize1_TokenA_ReturnsPortA(void)
{
    const char* token = "A";
    size_t map_size = sizeof(parser_port_name_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_port_name_map, map_size, token);
    TEST_ASSERT_EQUAL(PORT_A, actual);
}

void test_lookup_token_MapPortMap_MapSize1_TokenZ_ReturnsPortNone(void)
{
    const char* token = "Z";
    size_t map_size = sizeof(parser_port_name_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_port_name_map, map_size, token);
    TEST_ASSERT_EQUAL(PORT_NONE, actual);
}

void test_lookup_token_MapStateMap_MapSize2_TokenHIGH_ReturnsStateHigh(void)
{
    const char* token = "high";
    size_t map_size = sizeof(parser_state_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_state_map, map_size, token);
    TEST_ASSERT_EQUAL(STATE_HIGH, actual);
}

void test_lookup_token_MapStateMap_MapSize2_TokenLOW_ReturnsStateLow(void)
{
    const char* token = "low";
    size_t map_size = sizeof(parser_state_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_state_map, map_size, token);
    TEST_ASSERT_EQUAL(STATE_LOW, actual);
}

void test_lookup_token_MapStateMap_MapSize2_TokenDEAD_ReturnsStateNone(void)
{
    const char* token = "dead";
    size_t map_size = sizeof(parser_state_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_state_map, map_size, token);
    TEST_ASSERT_EQUAL(STATE_NONE, actual);
}

void test_lookup_token_MapCommandMap_MapSize1_TokenGPIO_ReturnsCommandGpio(void)
{
    const char* token = "gpio";
    size_t map_size = sizeof(parser_command_name_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_command_name_map, map_size, token);
    TEST_ASSERT_EQUAL(COMMAND_GPIO, actual);
}

void test_lookup_token_MapCommandMap_MapSize1_TokenDEADBEEF_ReturnsCommandNone(void)
{
    const char* token = "deadbeef";
    size_t map_size = sizeof(parser_command_name_map) / sizeof(token_map_t);
    int8_t actual = lookup_token(parser_command_name_map, map_size, token);
    TEST_ASSERT_EQUAL(COMMNAD_NONE, actual);
}


/*****************************************
*          LOOKUP_TOKEN TESTS            *
*****************************************/

void test_lookup_command_descriptor_TypeGpio_ReturnsCommandRuleGpio(void)
{
    command_type_t type = COMMAND_GPIO;
    const command_descriptor_t* rule = lookup_command_descriptor(type);
    TEST_ASSERT_EQUAL(COMMAND_GPIO, rule->type);
}

void test_lookup_command_descriptor_TypeUnknown_ReturnsNull(void)
{
    command_type_t type = (command_type_t) 64;
    const command_descriptor_t* rule = lookup_command_descriptor(type);
    TEST_ASSERT_NULL(rule);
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
    RUN_TEST(test_parse_input_VeryLongInputString_ReturnsCommandErrorTooLong);
    // parse_command_gpio_args
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPortA);
    RUN_TEST(test_parse_command_gpio_args_PortQ_Pin1_StateHigh_ReturnsCommandTypeErrorInvalidArgument);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsPin1);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin666_StateHigh_ReturnsCommandErrorInvalidArgument);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateHigh_ReturnsStateHigh);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateLow_ReturnsStateLow);
    RUN_TEST(test_parse_command_gpio_args_PortA_Pin1_StateDead_ReturnsCommandErrorInvalidArgument);
    // lookup_token tests
    RUN_TEST(test_lookup_token_MapPortMap_MapSize1_TokenA_ReturnsPortA);
    RUN_TEST(test_lookup_token_MapPortMap_MapSize1_TokenZ_ReturnsPortNone);
    RUN_TEST(test_lookup_token_MapStateMap_MapSize2_TokenHIGH_ReturnsStateHigh);
    RUN_TEST(test_lookup_token_MapStateMap_MapSize2_TokenLOW_ReturnsStateLow);
    RUN_TEST(test_lookup_token_MapStateMap_MapSize2_TokenDEAD_ReturnsStateNone);
    RUN_TEST(test_lookup_token_MapCommandMap_MapSize1_TokenGPIO_ReturnsCommandGpio);
    RUN_TEST(test_lookup_token_MapCommandMap_MapSize1_TokenDEADBEEF_ReturnsCommandNone);
    // lookup_command_descriptor tests
    RUN_TEST(test_lookup_command_descriptor_TypeGpio_ReturnsCommandRuleGpio);
    RUN_TEST(test_lookup_command_descriptor_TypeUnknown_ReturnsNull);
    return UNITY_END();
}
