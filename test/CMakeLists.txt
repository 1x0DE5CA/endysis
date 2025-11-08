set(CMOCK_ROOT "${CMAKE_SOURCE_DIR}/external/CMock")
set(MOCKS_DIR "${CMAKE_SOURCE_DIR}/test/mocks")

add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/mocks/mock_hal.c"
    COMMAND ruby
            "${CMOCK_ROOT}/lib/cmock.rb"
            -o"${CMAKE_SOURCE_DIR}/external/CMockConfig.yml"
            "${CMAKE_SOURCE_DIR}/hal/hal.h"
    DEPENDS "${CMAKE_SOURCE_DIR}/hal/hal.h"
)

add_library(mock_hal
    "${CMAKE_CURRENT_BINARY_DIR}/mocks/mock_hal.c"
)

target_include_directories(mock_hal PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/hal"
)

target_link_libraries(mock_hal PUBLIC
    Unity
    CMock
)

add_executable(test_parser test_parser.c)
add_executable(test_executor test_executor.c)

target_include_directories(test_executor PUBLIC
    "${CMAKE_CURRENT_BINARY_DIR}/mocks"
)

target_link_libraries(test_parser PRIVATE
    endysis
    Unity
)

target_link_libraries(test_executor PRIVATE
    endysis
    Unity
    mock_hal
)

add_test(NAME test_parser COMMAND test_parser)
add_test(NAME test_executor COMMAND test_executor)
