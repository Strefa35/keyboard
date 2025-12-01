cmake_minimum_required(VERSION 3.20)

project(Keyboard 
    VERSION 0.0.1 
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "CMAKE_CURRENT_SOURCE_DIR: ${CMAKE_CURRENT_SOURCE_DIR}")


add_executable(Keyboard
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
)

target_include_directories(Keyboard
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)
