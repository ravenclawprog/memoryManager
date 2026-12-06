#include "pool_allocator.hpp"

#include <cassert>
#include <cstdint>
#include <algorithm>

PoolAllocator::PoolAllocator(MemorySource &sourceParam, size_t blockSizeParam, size_t blockCountParam, size_t aligmentParam)
    : source{sourceParam}, blockSize{alignUp(std::max(blockSize, sizeof(FreeNode)), alignment)}, blockCount{blockCountParam}, alignment{aligmentParam}, totalBytes(blockSizeParam * blockCountParam), buffer{nullptr}, freeList{nullptr}, allocatedBlocksCount{0}
{
    buffer = source.allocateBuffer(totalBytes, alignment);
    assert(buffer != nullptr);

    auto *base = static_cast<uint8_t *>(buffer);
    for (size_t i = 0; i < blockCount; ++i)
    {
        auto *node = reinterpret_cast<FreeNode *>(base + i * blockSize);
        node->next = freeList;
        freeList = node;
    }
}

PoolAllocator::~PoolAllocator()
{
    assert(allocatedBlocksCount == 0 && "Memory leak: not all blocks were returned to the pool!");
    source.deallocateBuffer(buffer, totalBytes, alignment);
}

void *PoolAllocator::allocate() noexcept
{
    if (!freeList)
    {
        return nullptr;
    }

    FreeNode *node = freeList;
    freeList = node->next;
    ++allocatedBlocksCount;

    return static_cast<void *>(node);
}

void PoolAllocator::deallocate(void *ptr) noexcept
{
    if (!ptr)
        return;

    assert(owns(ptr) && "Pointer does not belong to this PoolAllocator!");
    assert(allocatedBlocksCount > 0 && "Double free detected!");

    auto *node = static_cast<FreeNode *>(ptr);
    node->next = freeList;
    freeList = node;
    --allocatedBlocksCount;
}

bool PoolAllocator::owns(const void *ptr) const noexcept
{
    auto addr = reinterpret_cast<uintptr_t>(ptr);
    auto start = reinterpret_cast<uintptr_t>(buffer);
    auto end = start + totalBytes;
    return (addr >= start) && (addr < end) && ((addr - start) % blockSize == 0);
}

constexpr size_t PoolAllocator::alignUp(size_t size, size_t alignment) noexcept
{
    return (size + alignment - 1) & ~(alignment - 1);
}
