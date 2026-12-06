#include "static_buffer_source.hpp"

#include <cassert>

StaticBufferSource::StaticBufferSource(void *bufferParam, size_t sizeParam) noexcept
: buffer(static_cast<uint8_t*>(bufferParam))
, bufSize(sizeParam)
, inUse(false)
{
}

void *StaticBufferSource::allocateBuffer(size_t bytes, size_t alignment)
{
    assert(!inUse && "StaticBufferSource can only serve one buffer!");
    uintptr_t raw_addr = reinterpret_cast<uintptr_t>(buffer);
    uintptr_t aligned_addr = (raw_addr + alignment - 1) & ~(alignment - 1);
    size_t offset = aligned_addr - raw_addr;

    assert(offset + bytes <= bufSize && "Static buffer is too small!");
    inUse = true;
    return nullptr;
}

void StaticBufferSource::deallocateBuffer(void *ptr, size_t bytes, size_t alignment) noexcept
{
    inUse = false;
}
