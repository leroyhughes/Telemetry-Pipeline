cmake_minimum_required(VERSION 3.20)
project(telemetry_pipeline VERSION 0.1.0 LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(telemetry_simulator src/simulator.cpp)
add_executable(telemetry_receiver src/receiver.cpp)
add_executable(telemetry_tests tests/test_telemtry.cpp)
target_link_libraries(telemetry_receiver PRIVATE ws2_32)
target_link_libraries(telemetry_simulator PRIVATE ws2_32)
target_include_directories(telemetry_tests PRIVATE src)

if(MSVC)
    target_compile_options(telemetry_receiver PRIVATE /W4 /permissive-)
else()
    target_compile_options(telemetry_receiver PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME telemetry_tests COMMAND telemetry_tests)