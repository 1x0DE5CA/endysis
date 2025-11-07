add_library(hal STATIC
    hal.c
)

target_include_directories(hal PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)