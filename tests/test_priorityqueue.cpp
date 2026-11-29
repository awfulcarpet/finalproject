#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <priorityqueue.hpp>

using namespace std;

TEST(test_pq_empty, start) {
	PriorityQueue q = PriorityQueue();
	EXPECT_EQ(q.size(), 0);
}

TEST(test_pq_empty, peek) {
	PriorityQueue q = PriorityQueue();
	EXPECT_THROW(q.peekMin(), std::out_of_range);
}

TEST(test_pq_empty, remove) {
	PriorityQueue q = PriorityQueue();
	EXPECT_THROW(q.extractMin(), std::out_of_range);
}

TEST(test_pq_all, insert_many) {
	PriorityQueue q = PriorityQueue();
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
