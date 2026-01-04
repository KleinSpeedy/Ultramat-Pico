cmake_minimum_required(VERSION 3.20)
include(pico_sdk_import.cmake)

project(UltramatPico C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

set(COMPILE_FLAGS
    "-Wall" "-Werror" "-Os"
    "$<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>"
    "$<$<COMPILE_LANGUAGE:CXX>:-std=c++20>"
    "$<$<COMPILE_LANGUAGE:C>:-std=c11>"
)
set(COMPILE_DEFS
    "-DPICO_STDIO_USB_CONNECT_WAIT_TIMEOUT_MS=1000"
)

pico_sdk_init()

set(NANOPB_SRC_ROOT_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/ext/nanopb")
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${NANOPB_SRC_ROOT_FOLDER}/extra)
find_package(Nanopb REQUIRED)

nanopb_generate_cpp(TARGET proto RELPATH proto
    proto/commands.proto
)

# Add AccelStepper Pico port
add_subdirectory(${CMAKE_SOURCE_DIR}/ext/AccelStepper_Pico)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/motor_handler.cpp
    src/CommandHandler.cpp
    src/CommsHandler.cpp
    src/impl_commands.cpp
    src/util/ErrorHandling.cpp
)
target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    pico_status_led
    pico_multicore
    AccelStepper_Pico
    proto
)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_BINARY_DIR}
)
target_compile_options(${PROJECT_NAME} PRIVATE
    ${COMPILE_FLAGS}
)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    ${COMPILE_DEFS}
)

pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_add_extra_outputs(${PROJECT_NAME})

# Binary version information
find_package(Git)
add_custom_target(version-info
    ${CMAKE_COMMAND} -D SRC=${CMAKE_SOURCE_DIR}/scripts/cmake/ultra_version.h.in
    -D DST=${CMAKE_BINARY_DIR}/ultra_version.h
    -D GIT_EXECUTABLE=${GIT_EXECUTABLE}
    -P ${CMAKE_SOURCE_DIR}/scripts/cmake/version-header.cmake
)
add_dependencies(${PROJECT_NAME} version-info)
