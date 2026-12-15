cmake_minimum_required(VERSION 4.1)
project(EulerGraf)

set(CMAKE_CXX_STANDARD 20)

add_executable(EulerGraf
        main/main.cpp
        src/euler_graph.cpp
        include/euler_graph.h
        include/graph_rand.h
)

target_include_directories(EulerGraf PRIVATE
        ${CMAKE_SOURCE_DIR}/include)

target_link_options(EulerGraf PRIVATE -Wl,-stack_size,0x20000000)