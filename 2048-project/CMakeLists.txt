cmake_minimum_required(VERSION 3.26)
project(student_code C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(student_code
        common.h
        game.c
        game.h
        main.c
        main.h
        session.c
        session.h
        utils.c
        utils.h)
