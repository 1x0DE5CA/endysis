add_library(Unity STATIC
    Unity/src/unity.c
)

add_library(CMock STATIC
    CMock/src/cmock.c
)

target_include_directories(Unity PUBLIC
    Unity/src
)

target_include_directories(CMock PUBLIC
    CMock/src
    Unity/src
)
