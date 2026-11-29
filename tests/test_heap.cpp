#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <heap.hpp>

using namespace std;

TEST(test_heap_peek, empty_peek) {
	Heap h = Heap();
	EXPECT_THROW(h.peek(), std::out_of_range);
}
