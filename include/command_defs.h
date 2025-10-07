#pragma once

typedef enum {
    COMMAND_GPIO,
} command_type_t;

typedef struct {
    command_type_t type;
} command_t;
