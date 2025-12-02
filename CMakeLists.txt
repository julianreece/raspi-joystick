
cmake_minimum_required(VERSION 3.13)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(joystick C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(joystick
    main.c
    uart.c
    mcp3008.c
    ht16k33.c
    motor.c
)
pico_enable_stdio_usb(joystick 1)
pico_enable_stdio_uart(joystick 1)
pico_add_extra_outputs(joystick)

target_link_libraries(joystick
    pico_stdlib
    hardware_adc
    hardware_i2c
    hardware_pwm
    hardware_spi
)
