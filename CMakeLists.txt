cmake_minimum_required(VERSION 3.15)

project(GPIImages LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find SDL3
find_package(SDL3 CONFIG REQUIRED)

# Create executable
add_executable(GPIImages WIN32
    main.c
    drawing.c
)

# Link SDL3
target_link_libraries(GPIImages PRIVATE SDL3::SDL3)
