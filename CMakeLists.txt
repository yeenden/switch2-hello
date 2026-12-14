cmake_minimum_required(VERSION 3.13)

project(switch2_hello C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NINTENDO_SWITCH2)
    add_executable(switch2_hello source/main.c)
    target_link_libraries(switch2_hello PRIVATE EGL GLESv2 nx m)
    nx_create_nro(switch2_hello)
else()
    set(APP_SUFFIX "_lichii")
    add_executable(switch2_hello_lichii source/lichii.c)
    target_link_libraries(switch2_hello_lichii PRIVATE nx m)
    nx_create_nro(switch2_hello_lichii)
endif()

find_program(HOST_PYTHON python3 NO_CMAKE_FIND_ROOT_PATH)
if(NOT HOST_PYTHON)
    message(FATAL_ERROR "Install Python 3 with Pillow to embed the icon")
endif()
add_custom_command(OUTPUT icon.c
    COMMAND "${HOST_PYTHON}" "${CMAKE_CURRENT_SOURCE_DIR}/assets/embed.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon-256.png" "${CMAKE_CURRENT_BINARY_DIR}/icon.c"
    DEPENDS assets/embed.py assets/icon-256.png VERBATIM)
target_sources(${PROJECT_NAME}${APP_SUFFIX} PRIVATE source/scene.c "${CMAKE_CURRENT_BINARY_DIR}/icon.c")
