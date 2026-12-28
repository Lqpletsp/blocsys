cmake_minimum_required(VERSION 3.20)
project(cpu_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpu_sim
    main.cpp
)

target_include_directories(cpu_sim PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

if(MSVC)
    target_compile_options(cpu_sim PRIVATE /W4)
else()
    target_compile_options(cpu_sim PRIVATE -Wall -Wextra -Wpedantic)
endif()
