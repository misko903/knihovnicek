cmake_minimum_required(VERSION 3.13)
project(knihovnicek CXX C)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(KN_DEVICE "Build the PocketBook application (needs the PocketBook SDK)" OFF)
set(KN_VERSION "dev" CACHE STRING "Version shown in the application")

add_subdirectory(src/core)

if(KN_DEVICE)
    include(cmake/device.cmake)
else()
    file(GLOB KN_TEST_SOURCES ${CMAKE_SOURCE_DIR}/tests/*.cpp)
    add_executable(ktests ${KN_TEST_SOURCES})
    target_link_libraries(ktests PRIVATE kcore)
    enable_testing()
    add_test(NAME ktests COMMAND ktests WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
endif()
