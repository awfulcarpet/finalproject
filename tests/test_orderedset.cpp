#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <orderedset.hpp>

using namespace std;

TEST(test_orderedset_initial, empty) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.size(), 0);
	EXPECT_EQ(s.size(), 0);
	EXPECT_EQ(s.size(), 0);
	EXPECT_EQ(s.size(), 0);
}

TEST(test_orderedset_insert, one_insert) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.insert(1), true);
	EXPECT_EQ(s.size(), 1);
}

TEST(test_orderedset_insert, duplicate_insert) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.insert(1), true);
	EXPECT_EQ(s.insert(1), false);
	EXPECT_EQ(s.size(), 1);
}

TEST(test_orderedset_insert, two_insert) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.insert(1), true);
	EXPECT_EQ(s.insert(3), true);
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

TEST(test_orderedset_remove, empty) {
	OrderedSet s = OrderedSet();
	EXPECT_EQ(s.remove(5), false);
}

TEST(test_orderedset_remove, exists) {
	OrderedSet s = OrderedSet();
	s.insert(5);
	s.insert(3);
	s.insert(2);
	s.insert(9);
	s.insert(10);
	EXPECT_EQ(s.remove(5), true);
	EXPECT_EQ(s.size(), 4);
}

TEST(test_orderedset_remove, doesnt_exist) {
	OrderedSet s = OrderedSet();
	s.insert(5);
	s.insert(3);
	s.insert(2);
	s.insert(9);
	s.insert(10);
	EXPECT_EQ(s.remove(1), false);
	EXPECT_EQ(s.size(), 4);
}

TEST(test_orderedset_inorder, print) {
	OrderedSet s = OrderedSet();
	s.insert(2);
	s.insert(1);
	s.insert(3);
	s.insert(5);
	s.insert(6);
	s.insert(4);
	auto print = [](int x) -> void {
		cout << x << endl;
	};
    testing::internal::CaptureStdout();
	s.inOrder(print);
    string output = testing::internal::GetCapturedStdout();
	string exp = "1\n2\n3\n4\n5\n6\n";
	EXPECT_EQ(output, exp);
}

TEST(test_orderedset_min, empty) {
	OrderedSet s = OrderedSet();
	EXPECT_THROW(s.min(), out_of_range);
}

TEST(test_orderedset_min, multiple) {
	OrderedSet s = OrderedSet();
	s.insert(2);
	s.insert(1);
	s.insert(3);
	s.insert(5);
	s.insert(6);
	s.insert(4);
	EXPECT_EQ(s.min(), 1);
}

TEST(test_orderedset_max, empty) {
	OrderedSet s = OrderedSet();
	EXPECT_THROW(s.max(), out_of_range);
}

TEST(test_orderedset_max, multiple) {
	OrderedSet s = OrderedSet();
	s.insert(2);
	s.insert(1);
	s.insert(3);
	s.insert(5);
	s.insert(6);
	s.insert(4);
	EXPECT_EQ(s.max(), 6);
}
