#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <benchmark.hpp>
#include <priorityqueue.hpp>

using namespace std;

TEST(test_pq_initial, empty) {
	PQOnHeap q = PQOnHeap();
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
}

TEST(test_pq_peek, empty) {
	PQOnHeap q = PQOnHeap();
	EXPECT_THROW(q.peekMin(), std::out_of_range);
}

TEST(test_pq_insert, many) {
	PQOnHeap q = PQOnHeap();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pq_insert, duplicate) {
	PQOnHeap q = PQOnHeap();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pq_peek, multiple_items) {
	PQOnHeap q = PQOnHeap();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.peekMin(), 2);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pq_remove, empty) {
	PQOnHeap q = PQOnHeap();
	EXPECT_THROW(q.extractMin(), std::out_of_range);
}


TEST(test_pq_all, insert_extract__many) {
	PQOnHeap q = PQOnHeap();
	int vals[] = { 3, 1, 4, 9, 30, 20 };
	for (int i = 0; i < 6; i++) {
		q.insert(vals[i]);
	}
	EXPECT_EQ(q.peekMin(), 1);
	EXPECT_EQ(q.extractMin(), 1);
	EXPECT_EQ(q.extractMin(), 3);
	EXPECT_EQ(q.extractMin(), 4);
	EXPECT_EQ(q.extractMin(), 9);
	EXPECT_EQ(q.extractMin(), 20);
	EXPECT_EQ(q.extractMin(), 30);
}

TEST(test_pq_all, big) {
	PQOnHeap h = PQOnHeap();
	int n = 3000;
	int *inputs = generate(n);
	for (int i = 0; i < n; i++) {
		h.insert(inputs[i]);
	}
	int prev = 0;
	prev = h.extractMin();
	for (int i = 0; i < n - 1; i++) {
		int t = h.extractMin();
		EXPECT_EQ(t > prev, true);
	}
	delete[] inputs;
}
