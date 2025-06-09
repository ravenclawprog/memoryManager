cmake_minimum_required(VERSION 3.9)

project(memoryManagerMain)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_subdirectory("src")
add_subdirectory("test")

add_compile_options("-fno-permissive")
# add_executable(memoryManagerMain)
# target_sources(memoryManagerMain PRIVATE "main.cpp")
# target_include_directories(memoryManagerMain PRIVATE "src/include/")
# target_link_libraries(memoryManagerMain eventSystem)

enable_testing()