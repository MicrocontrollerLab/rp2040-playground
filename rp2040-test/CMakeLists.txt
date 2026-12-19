
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Raspberry Pi Pico VS Code Extension configuration
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()

set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)

if(EXISTS ${picoVscode})
    include(${picoVscode})
endif()

set(PICO_BOARD waveshare_rp2040_zero CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(rp2040-test C CXX ASM)

pico_sdk_init()

# Harbys SSD1306 library
set(HARBYS_PATH
    "${CMAKE_CURRENT_LIST_DIR}/lib/pico-ssd1306-master/pico-ssd1306-master"
)

add_executable(rp2040-test
    rp2040-test.cpp

    src/app/setup.cpp
    src/app/loop.cpp

    src/display/oled/oled_display.cpp
    src/display/oled/screens/oled_screens.cpp
    src/display/oled/animations/oled_animation.cpp

    # Harbys library source files
    ${HARBYS_PATH}/ssd1306.cpp
    ${HARBYS_PATH}/frameBuffer/FrameBuffer.cpp
    ${HARBYS_PATH}/textRenderer/TextRenderer.cpp
)

pico_set_program_name(rp2040-test "rp2040-test")
pico_set_program_version(rp2040-test "0.1")

pico_enable_stdio_uart(rp2040-test 0)
pico_enable_stdio_usb(rp2040-test 1)

target_link_libraries(rp2040-test
    pico_stdlib
    hardware_i2c
)

target_include_directories(rp2040-test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${HARBYS_PATH}
)

pico_add_extra_outputs(rp2040-test)
