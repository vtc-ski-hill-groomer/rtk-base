cmake_minimum_required(VERSION 3.13)
set(target "can2040_lib")

project(${target} C CXX ASM)
add_library(${target} INTERFACE)
target_sources(${target} INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}/can2040.c
)

target_include_directories(${target} INTERFACE .)

target_link_libraries(${target} INTERFACE
	pico_stdlib
	hardware_regs
	hardware_structs
)
