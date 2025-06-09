#include <gtest/gtest.h>
#include "customAllocator.hpp"

TEST(TestCustomAllocator, basic_allocation) {
  mem::CustomAllocator<int> memAllocator{};
}