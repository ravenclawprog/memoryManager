cmake_minimum_required(VERSION 3.9)

project(memoryManager VERSION 0.0.1 DESCRIPTION "memory manager library TBD")


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_library(memoryManager STATIC
    customAllocator.cpp
)
target_include_directories(memoryManager PUBLIC ../include)
set_target_properties(memoryManager PROPERTIES LINKER_LANGUAGE CXX)
set_target_properties(memoryManager PROPERTIES VERSION ${PROJECT_VERSION})
# set_target_properties(memoryManager PROPERTIES PUBLIC_HEADER include/customAllocator.hpp)

target_include_directories(memoryManager PRIVATE include)
