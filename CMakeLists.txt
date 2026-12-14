cmake_minimum_required(VERSION 3.13)

project(switch2_hello C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(switch2_hello
    source/main.c
)

target_link_libraries(switch2_hello PRIVATE
    EGL
    GLESv2
    nx
    m
)

nx_create_nro(switch2_hello)
