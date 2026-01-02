cmake_minimum_required(VERSION 3.10)
set(PROJECT_NAME bomberman)
project(${PROJECT_NAME} VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
file(GLOB_RECURSE SRC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# Exclude build directory files from the source list (prevents CMake's internal files from
# being accidentally compiled into the target when the build directory is inside the source tree)
set(FILTERED_SRC "")
foreach(_f ${SRC_FILES})
    string(FIND "${_f}" "${CMAKE_CURRENT_BINARY_DIR}" _pos)
    if(_pos EQUAL -1)
        list(APPEND FILTERED_SRC ${_f})
    endif()
endforeach()
set(SRC_FILES ${FILTERED_SRC})

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)
add_executable(${PROJECT_NAME} ${SRC_FILES})
target_link_libraries(${PROJECT_NAME}
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
