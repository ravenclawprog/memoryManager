#include <gtest/gtest.h>
#include "custom_allocator.hpp"

TEST(TestCustomAllocator, basic_allocation) {
  mem::CustomAllocator<int> memAllocator{};
  int *intPtr = memAllocator.allocateObject();
  ASSERT_NE(intPtr, nullptr);
  memAllocator.deallocate(intPtr);
}

TEST(TestCustomAllocator, sequence_allocation) {
  mem::CustomAllocator<int> memAllocator{};
  int *intPtr1 = memAllocator.allocateObject();
  int *intPtr2 = memAllocator.allocateObject();
  ASSERT_NE(intPtr1, nullptr);
  ASSERT_NE(intPtr2, nullptr);
  size_t differenceGot = reinterpret_cast<uintptr_t>(intPtr2) - reinterpret_cast<uintptr_t>(intPtr1);
  size_t differenceWant = ((sizeof(int) + alignof(int) - 1) / alignof(int)) * alignof(int);
  ASSERT_EQ(differenceGot, differenceWant);
  memAllocator.deallocate(intPtr2);
  memAllocator.deallocate(intPtr1);
}