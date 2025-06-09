#include "customAllocator.hpp"

#include <algorithm>

namespace mem {
    template <typename T, size_t MaxSize>
    CustomAllocator<T, MaxSize>::CustomAllocator() {
        _engagedTable.reserve(MaxSize/sizeof(T));
    }

    template <typename T, size_t MaxSize>
    template <typename ...Args>
    T* CustomAllocator<T, MaxSize>::allocateObject(Args... arg){
        size_t objSize = sizeof(T);
        size_t offSet = findFirstFreeBlock(objSize);
        if((offSet + objSize) > reinterpret_cast<size_t>(&(_memory[0])) + _memory.size())
            throw std::bad_alloc();
        _engagedTable.push_back({reinterpret_cast<T*>(offSet), objSize});
        std::sort(_engagedTable.begin(), _engagedTable.end(), [](auto left, auto right) {return left.first < right.first;});
        return new ((void*)offSet) T(std::forward<Args>(arg)...);
    }
    template <typename T, size_t MaxSize>
    template <typename U, typename ...Args>
    T* CustomAllocator<T, MaxSize>::allocateObject(Args... arg) {
        size_t objSize = sizeof(U);
        size_t offSet = findFirstFreeBlock(objSize);
        if((offSet + objSize) > reinterpret_cast<size_t>(&(_memory[0])) + _memory.size())
            throw std::bad_alloc();
        _engagedTable.push_back({reinterpret_cast<T*>(offSet), objSize});
        std::sort(_engagedTable.begin(), _engagedTable.end(), [](auto left, auto right) {return left.first < right.first;});
        return new ((void*)offSet) U(std::forward<Args>(arg)...);
    }
    template <typename T, size_t MaxSize>
    void CustomAllocator<T, MaxSize>::deallocate(T* pointer) {
        typename std::vector<std::pair<T*, size_t>>::iterator it = std::find_if(_engagedTable.begin(), _engagedTable.end(), 
        [pointer](const std::pair<T*,size_t>& element){ return element.first == pointer;});
        if(it != _engagedTable.end()) {
            (*it).first->~T();
            _engagedTable.erase(it);
        } else {
            throw std::exception();
        }
    }

    template <typename T, size_t MaxSize>
    void CustomAllocator<T, MaxSize>::reset() {
        _engagedTable.clear();
    }

    template <typename T, size_t MaxSize>
    CustomAllocator<T, MaxSize>::~CustomAllocator() {
        reset();
    }
    template class CustomAllocator<int>;
} // namespace mem