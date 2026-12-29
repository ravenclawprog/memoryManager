#include "mmap_buffer_source.hpp"

#include <sys/mman.h>
#include <cassert>
#include <memory>

MmapBufferSource::MmapBufferSource()
{
}

void *MmapBufferSource::allocateBuffer(size_t bytes, size_t alignment)
{
    assert(!inUse && "Buffer already allocated");
    size_t totalSize = bytes + alignment - 1;
    void *rawAddr = mmap(nullptr, totalSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if(rawAddr == MAP_FAILED) {
        return nullptr;
    }
    buffer = reinterpret_cast<uint8_t*>(rawAddr);
    bufSize = totalSize;

    void* alignedAddr = rawAddr;
    size_t space = totalSize;

    std::align(alignment, bytes, alignedAddr, space);

    inUse = true;
    return alignedAddr;
}

void MmapBufferSource::deallocateBuffer(void *ptr, size_t bytes, size_t alignment) noexcept
{
    if(inUse) {
        if ((ptr == buffer) && bufSize == (bytes + alignment - 1)) {
            int err = munmap(buffer, bufSize);
            inUse = false;
        }
    }
}

MmapBufferSource::~MmapBufferSource()
{
    deallocateBuffer(buffer, bufSize, 0);
}
