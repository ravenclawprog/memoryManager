#include <gtest/gtest.h>
#include "custom_allocator.hpp"

TEST(TestCustomAllocator, basic_allocation) {
  mem::CustomAllocator<int> memAllocator{};
  int *intPtr = memAllocator.allocateObject();
  ASSERT_NE(intPtr, nullptr);
  memAllocator.deallocate(intPtr);
}