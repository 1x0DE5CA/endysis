cmake_minimum_required(VERSION 3.15...4.0)

project(
    endysis
    VERSION 0.1
    LANGUAGES C)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
   include(CTest)
endif()

add_subdirectory(src)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME AND BUILD_TESTING)
    add_subdirectory(external)
    add_subdirectory(test)
endif()

