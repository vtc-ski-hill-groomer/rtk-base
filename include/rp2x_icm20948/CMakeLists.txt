cmake_minimum_required(VERSION 3.13)
set(target "rp2x_icm20948_lib")

project(${target} C CXX ASM)
add_library(${target} INTERFACE)

target_sources(${target} INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}/rp2x_icm20948.c
)

target_include_directories(${target} INTERFACE .)

target_link_libraries(${target} INTERFACE
	pico_stdlib
	hardware_i2c
)
