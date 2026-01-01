cmake_minimum_required(VERSION 3.10)
set(PROJECT_NAME bomberman)
project(${PROJECT_NAME} VERSION 1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
file(GLOB_RECURSE SRC_FILES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# Create the executable target first
add_executable(${PROJECT_NAME} ${SRC_FILES})

# Arch_Linux - for development, we'll use system SFML
# find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)
# target_link_libraries(${PROJECT_NAME}
#     SFML::Graphics
#     SFML::Window
#     SFML::System
#     SFML::Audio
# )

# Debian/Ubuntu - for development, we'll use local SFML
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/SFML/include)
file(GLOB_RECURSE SFML_LIB_FILES ${CMAKE_CURRENT_SOURCE_DIR}/SFML/lib/*.a)
target_link_libraries(${PROJECT_NAME} ${SFML_LIB_FILES})

# Copy data files
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})