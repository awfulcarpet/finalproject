#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <iostream>
#include <bst.hpp>


using namespace std;

TEST(test_bst_initial, empty) {
	BST b = BST();
	EXPECT_EQ(b.size(), 0);
	EXPECT_EQ(b.size(), 0);
	EXPECT_EQ(b.size(), 0);
	EXPECT_EQ(b.size(), 0);
	EXPECT_EQ(b.size(), 0);
}

TEST(test_bst_insert, once) {
	BST b = BST();
	b.insert(2);

	Node *node = b.getNode(2);
	EXPECT_EQ(node->val, 2);
};

TEST(test_bst_insert, duplicate) {
	BST b = BST();
	b.insert(2);
	Node *node = b.getNode(2);
	EXPECT_EQ(node->val, 2);
	EXPECT_THROW(b.insert(2), invalid_argument);
};

TEST(test_bst_insert, three_items) {
	BST b = BST();
	b.insert(2);
	b.insert(1);
	b.insert(5);

	Node *n2 = b.getNode(2);
	Node *n1 = b.getNode(1);
	Node *n5 = b.getNode(5);

	EXPECT_NE(n2, nullptr);
	EXPECT_NE(n1, nullptr);
	EXPECT_NE(n5, nullptr);

	EXPECT_EQ(n2->val, 2);
	EXPECT_EQ(n2->right, n5);
	EXPECT_EQ(n2->left, n1);
};

TEST(test_bst_remove, empty) {
	BST b = BST();
	EXPECT_THROW(b.remove(0), std::out_of_range);
}

TEST(test_bst_remove, doesnt_exist) {
	BST b = BST();
	b.insert(2);
	EXPECT_THROW(b.remove(4), std::invalid_argument);
}

TEST(test_bst_remove, no_child) {
	BST b = BST();
	b.insert(2);
	b.insert(3);
	b.insert(4);
	b.remove(4);
	EXPECT_EQ(b.size(), 2);
	EXPECT_EQ(b.getNode(4), nullptr);
}

TEST(test_bst_remove, left_child) {
	BST b = BST();
	b.insert(2);
	b.insert(4);
	b.insert(3);
	b.remove(4);
	EXPECT_EQ(b.size(), 2);
	EXPECT_EQ(b.getNode(4), nullptr);
	EXPECT_NE(b.getNode(3), nullptr);
}
TEST(test_bst_remove, right_child) {
	BST b = BST();
	b.insert(2);
	b.insert(3);
	b.insert(4);
	b.remove(3);
	EXPECT_EQ(b.size(), 2);
	EXPECT_EQ(b.getNode(3), nullptr);
	EXPECT_NE(b.getNode(4), nullptr);
}
TEST(test_bst_remove, two_child) {
	BST b = BST();
	b.insert(2);
	b.insert(1);
	b.insert(3);
	b.insert(5);
	b.insert(6);
	b.insert(4);
	b.remove(5);
	EXPECT_EQ(b.size(), 5);
	EXPECT_EQ(b.getNode(5), nullptr);
	EXPECT_NE(b.getNode(4), nullptr);
	EXPECT_NE(b.getNode(6), nullptr);
}

TEST(test_bst_inorder, print) {
	BST b = BST();
	b.insert(2);
	b.insert(1);
	b.insert(3);
	b.insert(5);
	b.insert(6);
	b.insert(4);
	auto print = [](int x) -> void {
		cout << x << endl;
	};
    testing::internal::CaptureStdout();
	b.inOrder(print);
    string output = testing::internal::GetCapturedStdout();
	string exp = "1\n2\n3\n4\n5\n6\n";
	EXPECT_EQ(output, exp);
}
