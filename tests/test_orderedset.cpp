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
