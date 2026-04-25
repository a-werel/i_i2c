cmake_minimum_required(VERSION 4.1)
project(${PACKAGE_NAME} CXX)

add_library(${PACKAGE_NAME} INTERFACE)
target_include_directories(${PACKAGE_NAME} INTERFACE include)

install(TARGETS ${PACKAGE_NAME} PUBLIC_HEADER DESTINATION "include/ne")

if(NOT BUILD_TESTING STREQUAL OFF)
    add_subdirectory(test)
endif()
