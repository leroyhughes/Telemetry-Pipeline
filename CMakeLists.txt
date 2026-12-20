cmake_minimum_required(VERSION 3.20)
project(telemetry_pipeline VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(telemetry_simulator src/simulator.cpp)
add_executable(telemetry_receiver src/receiver.cpp)
target_link_libraries(telemetry_receiver PRIVATE ws2_32)
target_link_libraries(telemetry_simulator PRIVATE ws2_32)

if(MSVC)
    target_compile_options(telemetry_receiver PRIVATE /W4 /permissive-)
else()
    target_compile_options(telemetry_receiver PRIVATE -Wall -Wextra -Wpedantic)
endif()