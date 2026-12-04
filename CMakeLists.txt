cmake_minimum_required(VERSION 3.16)
project(farmacia VERSION 2.0 LANGUAGES CXX)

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

add_library(farmacia_lib STATIC
    src/item_farmacia.cpp
    src/medicamento_comum.cpp
    src/medicamento_controlado.cpp
    src/dermocosmetico.cpp
    src/erros_farmacia.cpp
    src/dispensacao.cpp
)
target_include_directories(farmacia_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_options(farmacia_lib PRIVATE ${PORTAO_AVISOS})

add_executable(farmacia
    src/main.cpp
)
target_link_libraries(farmacia PRIVATE farmacia_lib)
target_compile_options(farmacia PRIVATE ${PORTAO_AVISOS})