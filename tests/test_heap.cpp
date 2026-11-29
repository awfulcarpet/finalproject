#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <heap.hpp>

using namespace std;

TEST(test_heap_peek, empty_peek) {
	Heap h = Heap();
	EXPECT_THROW(h.peek(), std::out_of_range);
}

TEST(test_heap_insert, empty_insert) {
	Heap h = Heap();

	int e = 1;
	h.insert(e);
	int r = h.peek();
	EXPECT_EQ(e, r);
};

TEST(test_heap_insert, max_insert) {
	Heap h = Heap();

	int min = 400;
	h.insert(6000);
	h.insert(min);
	int r = h.peek();
	EXPECT_EQ(min, r);

	min = 399;
	h.insert(min);
	r = h.peek();
	EXPECT_EQ(min, r);
};

TEST(test_heap_pop, empty_pop) {
	Heap h = Heap();
	EXPECT_THROW(h.pop(), std::out_of_range);
}
