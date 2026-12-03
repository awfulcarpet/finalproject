#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <benchmark.hpp>
#include <pq_on_bst.hpp>

using namespace std;

TEST(test_pqbst_initial, empty) {
	PQOnBST q = PQOnBST();
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
	EXPECT_EQ(q.size(), 0);
}

TEST(test_pqbst_peek, empty) {
	PQOnBST q = PQOnBST();
	EXPECT_THROW(q.peekMin(), std::out_of_range);
}

TEST(test_pqbst_insert, many) {
	PQOnBST q = PQOnBST();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pqbst_insert, duplicate) {
	PQOnBST q = PQOnBST();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
	q.insert(4);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pqbst_peek, multiple_items) {
	PQOnBST q = PQOnBST();
	q.insert(3);
	q.insert(8);
	q.insert(2);
	q.insert(4);
	EXPECT_EQ(q.peekMin(), 2);
	EXPECT_EQ(q.size(), 4);
}

TEST(test_pqbst_remove, empty) {
	PQOnBST q = PQOnBST();
	EXPECT_THROW(q.extractMin(), std::out_of_range);
}


TEST(test_pqbst_all, insert_extract__many) {
	PQOnBST q = PQOnBST();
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

TEST(test_pqbst_all, mega) {
	PQOnBST h = PQOnBST();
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
