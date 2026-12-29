
add_library(PoolAllocatorLib STATIC 
    pool_allocator.cpp
)

target_link_libraries(PoolAllocatorLib PRIVATE MemorySourceIfaceLib)
target_compile_features(PoolAllocatorLib PRIVATE cxx_std_20)
target_include_directories(PoolAllocatorLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)