cmake_minimum_required(VERSION 4.1.1)
include(FindPackageHandleStandardArgs)
include(SelectLibraryConfigurations)

project(Deduplikado)
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_SOURCE_DIR}")
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_BUILD_TYPE RelWithDebInfo)

find_package(UTHash REQUIRED)
find_package(ZLIB REQUIRED)

file(GLOB SOURCES "src/*.c")

include_directories(
    ${ZLIB_INCLUDE_DIR}
    ${UTHash_INCLUDE_DIR}
    ${PROJECT_SOURCE_DIR}/src/include
)

link_libraries(
    ${ZLIB_LIBRARIES}
)

add_executable(deduplikado ${SOURCES})