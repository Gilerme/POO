cmake_minimum_required(VERSION 3.16)
project(farmacia VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(COM_GUI "Compila a interface grafica em Qt 6 Widgets" ON)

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

# Nucleo do dominio (100% independente de Qt)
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

# Executavel 1: interface de terminal
add_executable(farmacia
    src/main.cpp
)
target_link_libraries(farmacia PRIVATE farmacia_lib)
target_compile_options(farmacia PRIVATE ${PORTAO_AVISOS})

# Executavel 2: interface grafica Qt 6 Widgets (opcional)
if(COM_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(farmacia_gui
        src/gui/main_gui.cpp
        src/gui/janela_farmacia.cpp
    )
    target_include_directories(farmacia_gui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/gui
    )
    target_link_libraries(farmacia_gui PRIVATE farmacia_lib Qt6::Widgets)
    target_compile_options(farmacia_gui PRIVATE ${PORTAO_AVISOS})
endif()