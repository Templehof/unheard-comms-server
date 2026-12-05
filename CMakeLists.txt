cmake_minimum_required(VERSION 4.2)
project(unheard_comms_server)

set(CMAKE_CXX_STANDARD 23)

add_executable(unheard_comms_server main.cpp
        Utilities/AddrInfoResolver.cpp
        Utilities/AddrInfoResolver.h
        Utilities/SocketStore.cpp
        Utilities/SocketStore.h
        Utilities/Dispatchers.h)
