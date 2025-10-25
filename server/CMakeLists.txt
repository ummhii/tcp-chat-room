cmake_minimum_required(VERSION 3.22.1)
project(tcp_server)

set(CMAKE_CXX_STANDARD 20)

add_executable(tcp_server src/main.cpp
        src/networking/Server.cpp
        src/networking/Server.h)
