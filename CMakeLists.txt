cmake_minimum_required(VERSION 3.20...4.0)

project(Example VERSION 1.0 
                DESCRIPTION "For C99 CMake scratch projects" 
                LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(${PROJECT_NAME} src/main.c)

if(MSVC)
    # Sets the Visual Studio startup project to our project otherwise it will default to ALL_BUILD
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})
endif()