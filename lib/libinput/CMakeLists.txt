cmake_minimum_required(VERSION 4.0.0)
project(libinput C)

add_library(libinput
	src/lib.c
	src/lines.c
	)
target_include_directories(libinput
	PUBLIC include)
