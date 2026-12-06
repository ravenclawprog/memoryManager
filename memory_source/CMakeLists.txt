
add_library(MemorySourceLib STATIC 
    static_buffer_source.cpp
)

target_link_libraries(MemorySourceLib PRIVATE )
target_compile_features(MemorySourceLib PRIVATE cxx_std_20)
target_include_directories(MemorySourceLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)