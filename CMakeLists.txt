cmake_minimum_required(VERSION 3.10)

project(PO_Cpp)

set(CMAKE_CXX_STANDARD 17)

include_directories(${PROJECT_SOURCE_DIR}/includes)

add_executable(main
    src/main.cpp
    src/Object.cpp
    src/GameManager.cpp
)