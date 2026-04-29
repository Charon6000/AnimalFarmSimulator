cmake_minimum_required(VERSION 3.10)

project(PO_Cpp)

set(CMAKE_CXX_STANDARD 17)

find_package(Curses REQUIRED)
find_package(nlohmann_json REQUIRED)

file(GLOB SRC_FILES "${PROJECT_SOURCE_DIR}/src/*.cpp")
add_executable(main ${SRC_FILES})

target_include_directories(main PRIVATE
    ${PROJECT_SOURCE_DIR}/includes
    ${CURSES_INCLUDE_DIR}
)

target_link_libraries(main PRIVATE ${CURSES_LIBRARIES})
target_link_libraries(main PRIVATE nlohmann_json::nlohmann_json)
