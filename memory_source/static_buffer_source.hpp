#ifndef MEMORY_MANAGER_STATIC_BUFFER_SOURCE_HPP
#define MEMORY_MANAGER_STATIC_BUFFER_SOURCE_HPP

#include "memory_source.hpp" 
#include <cstddef>
#include <cstdint>

class StaticBufferSource: public MemorySource {
public:
    StaticBufferSource(void* bufferParam, size_t sizeParam) noexcept;

    void* allocateBuffer(size_t bytes, size_t alignment) override;
    
    void deallocateBuffer(void* ptr, size_t bytes, size_t alignment) noexcept override;
private:
    uint8_t* buffer;
    size_t bufSize;
    bool inUse;
};

#endif //MEMORY_MANAGER_MEMORY_SOURCE_HPP
