#ifndef MEMORY_MANAGER_MMAP_BUFFER_SOURCE_HPP
#define MEMORY_MANAGER_MMAP_BUFFER_SOURCE_HPP

#include "memory_source.hpp"

#include <cstddef>
#include <cstdint>

class MmapBufferSource: public MemorySource {
public:
    MmapBufferSource();
    
    void* allocateBuffer(size_t bytes, size_t alignment) override;
    
    void deallocateBuffer(void* ptr, size_t bytes, size_t alignment)  noexcept override;

    ~MmapBufferSource();
private:
    uint8_t *buffer;
    size_t bufSize;
    bool inUse;
};

#endif // MEMORY_MANAGER_MMAP_BUFFER_SOURCE_HPP