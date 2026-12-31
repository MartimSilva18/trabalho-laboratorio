cmake_minimum_required(VERSION 3.10)
project(Trabalho C)

set(CMAKE_C_STANDARD 90)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(Trabalho
        main.c
        util.c
        gestao.c
        treinos.c
        gestao.h
        gestao.h
        util.c
        util.h
        estruturas.h
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(Trabalho PRIVATE -Wall -Wextra -pedantic)
endif()