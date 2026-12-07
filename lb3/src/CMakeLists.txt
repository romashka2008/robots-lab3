cmake_minimum_required(VERSION 3.10)
project(robots CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB SOURCES "*.cpp")
add_executable(robots ${SOURCES})

foreach(data_file controls.txt level1.txt level2.txt display.txt)
	if(NOT CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
		configure_file(${data_file} ${data_file} COPYONLY)
	endif()
endforeach()
