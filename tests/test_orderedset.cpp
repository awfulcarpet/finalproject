#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <orderedset.hpp>

using namespace std;

TEST(test_orderedset_insert, one_insert) {
	OrderedSet s = OrderedSet();
	s.insert(1);
	EXPECT_EQ(s.size(), 1);
}

TEST(test_orderedset_insert, duplicate_insert) {
	OrderedSet s = OrderedSet();
	s.insert(1);
	bool r = s.insert(1);
	EXPECT_EQ(r, false);
	EXPECT_EQ(s.size(), 1);
}

TEST(test_orderedset_insert, two_insert) {
	OrderedSet s = OrderedSet();
	s.insert(1);
	s.insert(3);
	EXPECT_EQ(s.size(), 2);
}

TEST(test_orderedset_contains, exists) {
	OrderedSet s = OrderedSet();
	s.insert(1);
	s.insert(3);
	EXPECT_EQ(s.contains(3), true);
}

TEST(test_orderedset_contains, doesnt_exist) {
	OrderedSet s = OrderedSet();
	s.insert(1);
	s.insert(3);
	EXPECT_EQ(s.contains(5), false);
}

TEST(test_orderedset_contains, empty) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.contains(5), false);
}
