cmake_minimum_required(VERSION 3.16)
project(farmacia VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PORTAO_AVISOS
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

# Biblioteca das classes (sera populada no Commit 2)
add_library(farmacia_lib INTERFACE)
target_include_directories(farmacia_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(farmacia_lib INTERFACE ${PORTAO_AVISOS})

# Executavel principal
add_executable(farmacia
    src/main.cpp
)
target_link_libraries(farmacia PRIVATE farmacia_lib)
target_compile_options(farmacia PRIVATE ${PORTAO_AVISOS})