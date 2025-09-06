cmake_minimum_required(VERSION 3.20)
include(pico_sdk_import.cmake)

project(UltramatPico LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

pico_sdk_init()

# Add AccelStepper Pico port
add_subdirectory(${CMAKE_SOURCE_DIR}/ext/AccelStepper_Pico)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} pico_stdlib AccelStepper_Pico)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_BINARY_DIR}
)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_add_extra_outputs(${PROJECT_NAME})
