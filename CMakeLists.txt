cmake_minimum_required(VERSION 3.16)
project(HeadshotGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Opsi A: SFML sudah terinstall di sistem (apt/brew/vcpkg) -> pakai find_package
find_package(SFML 3 COMPONENTS Graphics Window System Audio QUIET)

if (NOT SFML_FOUND)
    message(STATUS "SFML 3 tidak ditemukan di sistem, akan diambil otomatis lewat FetchContent...")
    include(FetchContent)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(HeadshotGame
    src/main.cpp
    src/Game.cpp
)

target_link_libraries(HeadshotGame PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)

# Salin arial.ttf ke folder build supaya font ketemu saat run
configure_file(${CMAKE_SOURCE_DIR}/arial.ttf ${CMAKE_BINARY_DIR}/arial.ttf COPYONLY)

add_custom_command (TARGET HeadshotGame POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory 
                                                           ${CMAKE_SOURCE_DIR}/sounds
                                                           $<TARGET_FILE_DIR:HeadshotGame>/sounds)

add_custom_command (TARGET HeadshotGame POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory
                                                           ${CMAKE_SOURCE_DIR}/gambar
                                                           $<TARGET_FILE_DIR:HeadshotGame>/gambar ) 