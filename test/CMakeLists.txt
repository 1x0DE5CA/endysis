add_executable(test_parser test_parser.c)

target_link_libraries(test_parser PRIVATE
    endysis
    Unity
)

add_test(NAME test_parser COMMAND test_parser)
