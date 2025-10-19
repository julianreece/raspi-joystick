
cmake_minimum_required(VERSION 3.13)

include(lib/pico-sdk/pico_sdk_init.cmake)

project(joystick C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(joystick
    main.c
    uart.c
    ht16k33.c
)
pico_enable_stdio_usb(joystick 0)
pico_enable_stdio_uart(joystick 0)
pico_add_extra_outputs(joystick)

target_link_libraries(joystick 
    pico_stdlib
    hardware_adc
    hardware_i2c
)
