cmake_minimum_required(VERSION 3.22.1)
project(tcp_client)

set(CMAKE_CXX_STANDARD 20)

add_executable(tcp_client src/main.cpp
        src/networking/Client.cpp
        src/networking/Client.h)
