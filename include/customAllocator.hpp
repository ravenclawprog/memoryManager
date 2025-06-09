#ifndef MEMORY_MANAGER_CUSTOM_ALLOCATOR_H
#define MEMORY_MANAGER_CUSTOM_ALLOCATOR_H
#include <cstddef>
#include <array>
#include <vector>

namespace mem{
    template <typename T, size_t MaxSize = 1024>
    class CustomAllocator {
    public:
        CustomAllocator();
        template <typename ...Args>
        T* allocateObject(Args... arg);
        template <typename U, typename ...Args>
        T* allocateObject(Args... arg);
        void deallocate(T* pointer) ;
        void reset() ;
        ~CustomAllocator() ;
    private:
        size_t findFirstFreeBlock(size_t blockSize);
        alignas(alignof(T)) std::array<std::byte, MaxSize> _memory;
        std::vector<std::pair<T*, size_t>> _engagedTable;
    };    
}// namespace mem
#endif // MEMORY_MANAGER_CUSTOM_ALLOCATOR_H