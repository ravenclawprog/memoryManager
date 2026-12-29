#ifndef MEMORY_MANAGER_POOL_ALLOCATOR_H
#define MEMORY_MANAGER_POOL_ALLOCATOR_H

#include "memory_source.hpp"

#include <cstddef>

class PoolAllocator
{
public:
    PoolAllocator(MemorySource &sourceParam, size_t blockSizeParam, size_t blockCountParam, size_t aligmentParam = alignof(std::max_align_t));
    ~PoolAllocator();

    PoolAllocator(const PoolAllocator &) = delete;
    PoolAllocator &operator=(const PoolAllocator &) = delete;

    void *allocate() noexcept;
    void deallocate(void *ptr) noexcept;

private:
    bool owns(const void *ptr) const noexcept;

    static constexpr size_t alignUp(size_t size, size_t alignment) noexcept;

    struct FreeNode
    {
        FreeNode *next;
    };

    MemorySource &source;
    const size_t blockSize;
    const size_t blockCount;
    const size_t alignment;
    const size_t totalBytes;

    void *buffer = nullptr;
    FreeNode *freeList = nullptr;
    size_t allocatedBlocksCount;
};

#endif // MEMORY_MANAGER_POOL_ALLOCATOR_H