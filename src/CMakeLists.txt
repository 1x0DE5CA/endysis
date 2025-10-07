add_library(endysis STATIC
    parser.c
)

target_include_directories(endysis PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)
