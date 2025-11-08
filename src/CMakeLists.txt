add_library(endysis STATIC
    parser.c
    executor.c
)

target_include_directories(endysis PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/hal
)
