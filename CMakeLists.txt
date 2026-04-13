cmake_minimum_required(VERSION 3.26)
project(doble_code_interview)

set(CMAKE_CXX_STANDARD 17)

add_executable(doble_code_interview main.cpp
        ByteProcessor.cpp
        ByteProcessor.h
        StatViewer.cpp
        StatViewer.h
)
