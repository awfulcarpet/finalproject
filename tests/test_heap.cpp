#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <benchmark.hpp>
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

TEST(test_heap_insert, duplicate) {
	Heap h = Heap();

	h.insert(1);
	h.insert(1);
	EXPECT_EQ(h.peek(), 1);
	EXPECT_EQ(h.get_size(), 1);
};

TEST(test_heap_insert, one_insert) {
	Heap h = Heap();

	h.insert(400);
	h.insert(300);
	int r = h.peek();
	EXPECT_EQ(300, r);
};

TEST(test_heap_pop, empty_pop) {
	Heap h = Heap();
	EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(test_heap_pop, one_pop) {
	Heap h = Heap();
	h.insert(6);
	EXPECT_EQ(h.pop(), 6);
	EXPECT_THROW(h.pop(), std::out_of_range);
};

TEST(test_heap_all, three_item) {
	Heap h = Heap();

	h.insert(7);
	h.insert(2);
	h.insert(4);
	EXPECT_EQ(h.peek(), 2);
	EXPECT_EQ(h.pop(), 2);

	h.insert(8);
	EXPECT_EQ(h.pop(), 4);
	EXPECT_EQ(h.pop(), 7);
	EXPECT_EQ(h.pop(), 8);
	EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(test_heap_all, multi_item) {
	Heap h = Heap();

	int items[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

	for (int i = 10; i > 0; i--) {
		h.insert(items[i - 1]);
		EXPECT_EQ(h.peek(), items[i - 1]);
	}
	EXPECT_EQ(h.pop(), 1);
	EXPECT_EQ(h.pop(), 2);
	EXPECT_EQ(h.pop(), 3);
	EXPECT_EQ(h.pop(), 4);
	EXPECT_EQ(h.pop(), 5);
	EXPECT_EQ(h.pop(), 6);
	EXPECT_EQ(h.pop(), 7);
	EXPECT_EQ(h.pop(), 8);
	EXPECT_EQ(h.pop(), 9);
	EXPECT_EQ(h.pop(), 10);
	EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(test_heap_all, mega_list) {
	Heap h = Heap();

	int items[] = { 1, 2, 30, 3, 4, 5, 6, 7, 8, 9, 10, 320, 500, 7000, 10000, 100030};

	for (int i = 16; i > 0; i--) {
		h.insert(items[i - 1]);
	}
	EXPECT_EQ(h.pop(), 1);
	EXPECT_EQ(h.pop(), 2);
	EXPECT_EQ(h.pop(), 3);
	EXPECT_EQ(h.pop(), 4);
	EXPECT_EQ(h.pop(), 5);
	EXPECT_EQ(h.pop(), 6);
	EXPECT_EQ(h.pop(), 7);
	EXPECT_EQ(h.pop(), 8);
	EXPECT_EQ(h.pop(), 9);
	EXPECT_EQ(h.pop(), 10);
	EXPECT_EQ(h.pop(), 30);
	EXPECT_EQ(h.pop(), 320);
	EXPECT_EQ(h.pop(), 500);
	EXPECT_EQ(h.pop(), 7000);
	EXPECT_EQ(h.pop(), 10000);
	EXPECT_EQ(h.pop(), 100030);
	EXPECT_THROW(h.pop(), std::out_of_range);
}

TEST(test_heap_all, giant) {
	Heap h = Heap();
	int *inputs = generate(30000);
	for (int i = 0; i < 30000; i++) {
		h.insert(inputs[i]);
	}
	int prev = 0;
	prev = h.pop();
	for (int i = 0; i < 30000 - 1; i++) {
		int t = h.pop();
		EXPECT_EQ(t > prev, true);
	}
	delete[] inputs;
}
