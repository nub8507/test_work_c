cmake_minimum_required(VERSION 3.10)

project(test_work C)

file(GLOB SOURCE_FILES  "src/*.c")

add_executable(test_work ${SOURCE_FILES})

target_include_directories(test_work PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/inc)

