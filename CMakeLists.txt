cmake_minimum_required(VERSION 3.16)
project(AlchemistIncremental VERSION 0.1.0 LANGUAGES CXX)

option(ALCHEMIST_ENABLE_SANITIZERS "Enable runtime sanitizers for debug builds" ON)
option(ALCHEMIST_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_include_directories(${PROJECT_NAME} PRIVATE include)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    if(ALCHEMIST_WARNINGS_AS_ERRORS)
        target_compile_options(${PROJECT_NAME} PRIVATE /WX)
    endif()
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    if(ALCHEMIST_WARNINGS_AS_ERRORS)
        target_compile_options(${PROJECT_NAME} PRIVATE -Werror)
    endif()
endif()

if(ALCHEMIST_ENABLE_SANITIZERS AND NOT MSVC)
    target_compile_options(
        ${PROJECT_NAME}
        PRIVATE
            $<$<CONFIG:Debug>:-fsanitize=address,undefined>
            $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
    )
    target_link_options(
        ${PROJECT_NAME}
        PRIVATE
            $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    )
endif()
