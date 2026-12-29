#ifndef MEMORY_MANAGER_MEMORY_SOURCE_HPP
#define MEMORY_MANAGER_MEMORY_SOURCE_HPP

#include <cstddef>

class MemorySource {
public:
    virtual ~MemorySource() = default;

    virtual void* allocateBuffer(size_t bytes, size_t alignment) = 0;
    
    virtual void deallocateBuffer(void* ptr, size_t bytes, size_t alignment) noexcept = 0;
};

#endif //MEMORY_MANAGER_MEMORY_SOURCE_HPP
