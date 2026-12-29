
add_library(MemorySourceStaticLib STATIC 
    static_buffer_source.cpp
)

target_link_libraries(MemorySourceStaticLib PUBLIC MemorySourceIfaceLib)
target_compile_features(MemorySourceStaticLib PRIVATE cxx_std_20)
target_include_directories(MemorySourceStaticLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)