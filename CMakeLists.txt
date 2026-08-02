cmake_minimum_required(VERSION 3.16)

project(aabb)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(aabb
    src/main.cpp
    src/entityManager.cpp
    src/game.cpp
    src/vec2.cpp
    src/entity.cpp
)

target_include_directories(aabb PRIVATE include)

target_link_libraries(aabb PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

# Copy assets to build folder after every build
add_custom_command(TARGET aabb POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:aabb>/assets
)