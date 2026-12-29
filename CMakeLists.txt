cmake_minimum_required(VERSION 3.9)

project(MemoryManager)

include(CTest)

add_subdirectory("custom_allocator")
add_subdirectory("memory_source_iface")
add_subdirectory("memory_sources")
add_subdirectory("pool_allocator")
add_subdirectory("test")
