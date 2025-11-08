#pragma once

#include "command_defs.h"

void hal_init(void);
void hal_gpio_set_state(port_name_t, pin_number_t, state_t);
void hal_delay_ms(uint32_t);