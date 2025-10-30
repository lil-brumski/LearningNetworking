cmake_minimum_required(VERSION 3.31.6)

project(LearningNetworking VERSION 2025.10.30 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(Threads REQUIRED)
find_package(OpenCV 4.12 REQUIRED)
find_package(Eigen3 REQUIRED)

add_subdirectory(third_party/argparse)

add_executable(server_app src/main.cpp)

target_include_directories(server_app PRIVATE "${CMAKE_SOURCE_DIR}/third_party/asio/asio/include")

target_link_libraries(server_app PRIVATE argparse Threads::Threads ${OpenCV_LIBS})

option(USE_DEBUG "Debug build" OFF)

if(USE_DEBUG)
    if (MSVC)
        file(GLOB OpenCV_DLLS "${OpenCV_DIR}/../bin/*.dll")
        message(STATUS "OpenCV DLLs: ${OpenCV_DIR}")
        message(STATUS "OpenCV DLLs: ${OpenCV_DLLS}")
        add_custom_command(TARGET server_app
                     POST_BUILD
                     COMMAND ${CMAKE_COMMAND} -E copy_if_different
                     ${OpenCV_DLLS}
                     $<TARGET_FILE_DIR:server_app>)
    endif (MSVC)
endif(USE_DEBUG)