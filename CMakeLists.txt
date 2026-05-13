# Generated Cmake Pico project file
cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

if (NOT DEFINED ENV{PICO_SDK_PATH})
	set(PICO_SDK_PATH "~/pico/pico-sdk")
else()
	set(PICO_SDK_PATH "$ENV{PICO_SDK_PATH}")
endif()

# Pull in Raspberry Pi Pico SDK (must be before project)
include(external/pico_sdk_import.cmake)

if (PICO_SDK_VERSION_STRING VERSION_LESS "2.0.0")
  message(FATAL_ERROR "Raspberry Pi Pico SDK version 2.0.0 (or later) required. Your version is ${PICO_SDK_VERSION_STRING}")
endif()

set(target "rtk-base")
project(${target} C CXX ASM)
add_executable(${target})

add_subdirectory(include/can2040)
add_subdirectory(include/rp2x_icm20948)
add_subdirectory(include/rfm)
target_compile_definitions(${target} PRIVATE RFM69_HIGH_POWER)

pico_sdk_init()

pico_set_binary_type(${target} copy_to_ram)
target_link_libraries(${target} pico_stdlib pico_multicore)
target_link_libraries(${target}	can2040_lib rp2x_icm20948_lib rp2x_rfm69_lib)

pico_enable_stdio_uart(${target} 0)
pico_enable_stdio_usb(${target} 1)

target_sources(${target} PRIVATE src/main.c)

target_include_directories(${target} PRIVATE src)

pico_add_extra_outputs(${target})
