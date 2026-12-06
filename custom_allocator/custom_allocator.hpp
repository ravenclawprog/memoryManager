#ifndef MEMORY_MANAGER_CUSTOM_ALLOCATOR_H
#define MEMORY_MANAGER_CUSTOM_ALLOCATOR_H
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace mem
{
    template <typename T, size_t MaxSize = 1024>
    class CustomAllocator
    {
    public:
        CustomAllocator()
        {
            _engagedTable.reserve(MaxSize / sizeof(T));
        }

        template <typename... Args>
        T *allocateObject(Args&&... args)
        {
            return allocateImpl<T>(std::forward<Args>(args)...);
        }

        template <typename U, typename... Args>
        T *allocateObject(Args&&... args)
        {
            static_assert(std::is_base_of_v<T, U>, "U must derive from T");
            static_assert(alignof(U) <= alignof(std::max_align_t), "Over-aligned types are not supported");
            static_assert(std::has_virtual_destructor_v<T> || std::is_trivially_destructible_v<U>,
                          "Base class T must have a virtual destructor when allocating derived types");

            return allocateImpl<U>(std::forward<Args>(args)...);
        }

        void deallocate(T *pointer)
        {
            if (!pointer)
                return;

            auto it = std::find_if(_engagedTable.begin(), _engagedTable.end(),
                                   [pointer](const BlockInfo &block)
                                   { return block.objPtr == pointer; });

            if (it != _engagedTable.end())
            {
                it->objPtr->~T();
                _engagedTable.erase(it);
            }
            else
            {
                throw std::invalid_argument("Pointer does not belong to this allocator");
            }
        }

        void reset() noexcept
        {
            for (auto &block : _engagedTable)
            {
                block.objPtr->~T();
            }
            _engagedTable.clear();
        }

        ~CustomAllocator()
        {
            reset();
        }

        CustomAllocator(const CustomAllocator &) = delete;
        CustomAllocator &operator=(const CustomAllocator &) = delete;

    private:
        struct BlockInfo
        {
            uintptr_t rawAddr;
            T *objPtr;
            size_t size;
        };

        static constexpr uintptr_t alignUp(uintptr_t addr, size_t alignment) noexcept
        {
            return (addr + alignment - 1) & ~(static_cast<uintptr_t>(alignment) - 1);
        }

        template <typename TargetType, typename... Args>
        T *allocateImpl(Args&&... args)
        {
            constexpr size_t objSize = sizeof(TargetType);
            constexpr size_t objAlign = alignof(TargetType);

            uintptr_t alignedAddr = findFirstFreeBlock(objSize, objAlign);
            uintptr_t memEnd = reinterpret_cast<uintptr_t>(_memory.data()) + _memory.size();

            if (alignedAddr + objSize > memEnd)
                throw std::bad_alloc();

            TargetType *derivedPtr = new (reinterpret_cast<void *>(alignedAddr)) TargetType(std::forward<Args>(args)...);
            T *basePtr = static_cast<T *>(derivedPtr);

            _engagedTable.push_back({alignedAddr, basePtr, objSize});
            std::sort(_engagedTable.begin(), _engagedTable.end(),
                      [](const BlockInfo &left, const BlockInfo &right)
                      { return left.rawAddr < right.rawAddr; });

            return basePtr;
        }

        uintptr_t findFirstFreeBlock(size_t blockSize, size_t alignment) const noexcept
        {
            uintptr_t cursor = reinterpret_cast<uintptr_t>(_memory.data());

            for (const auto &block : _engagedTable)
            {
                uintptr_t alignedCursor = alignUp(cursor, alignment);

                if (block.rawAddr >= alignedCursor && (block.rawAddr - alignedCursor) >= blockSize)
                {
                    return alignedCursor;
                }
                cursor = block.rawAddr + block.size;
            }

            return alignUp(cursor, alignment);
        }

        alignas(std::max_align_t) std::array<std::byte, MaxSize> _memory;
        std::vector<BlockInfo> _engagedTable;
    };
} // namespace mem
#endif // MEMORY_MANAGER_CUSTOM_ALLOCATOR_H
