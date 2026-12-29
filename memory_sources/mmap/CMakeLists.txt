
add_library(MemorySourceMmapLib STATIC 
    mmap_buffer_source.cpp
)

target_link_libraries(MemorySourceMmapLib PUBLIC MemorySourceIfaceLib)
target_compile_features(MemorySourceMmapLib PRIVATE cxx_std_20)
target_include_directories(MemorySourceMmapLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)