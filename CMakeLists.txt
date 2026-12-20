cmake_minimum_required(VERSION 3.17)

project(engine C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(engine
    src/main.c
    src/nn.c
    src/maths.c
    src/dataset.c
    src/ui.c
)

target_include_directories(engine PRIVATE
    src
)

add_subdirectory(thirdparty/raylib)

target_link_libraries(engine PRIVATE
    m
    raylib
)

add_custom_command(TARGET engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/dataset"
            "${CMAKE_CURRENT_BINARY_DIR}/dataset"
    COMMENT "Copying dataset to build directory"
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
