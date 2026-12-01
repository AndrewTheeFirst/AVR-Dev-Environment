cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CUSTOM_LIBS_DIR "/workspace/development/libs")

project(avr_template)

add_executable(firmware)


add_subdirectory(
    ${CUSTOM_LIBS_DIR}/serial
    ${CMAKE_CURRENT_SOURCE_DIR}/build/serial
)

target_link_libraries(firmware
    PRIVATE 
        EZ_SERIAL
)

target_sources(firmware
    PRIVATE
        src/twi/avr_twi.c
        src/apds9960.c
        src/main.c
)

target_compile_options(firmware
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -O2
        -g
)

add_custom_command(TARGET firmware POST_BUILD
    COMMAND ${CMAKE_OBJCOPY}
        -O ihex
        -R .eeprom
        $<TARGET_FILE:firmware>
        ${CMAKE_CURRENT_BINARY_DIR}/firmware.hex

    COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:firmware>
)