#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bst.hpp>

using namespace std;

TEST(test_bst_insert, once) {
	BST b = BST();
	b.insert(2);

	Node *node = b.getNode(2);
	EXPECT_EQ(node->val, 2);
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

TEST(test_bst_remove, single) {
	// BST b = BST();
	// b.insert(2);
	// Node *n2 = b.getNode(2);
	// EXPECT_EQ(n2->val, 2);
	// EXPECT_EQ(n2->right, nullptr);
	// EXPECT_EQ(n2->left, nullptr);
	// Node *n = b.remove(2);
	// EXPECT_EQ(n->val, 2);
	// EXPECT_EQ(n->right, nullptr);
	// EXPECT_EQ(n->left, nullptr);
	// EXPECT_THROW(b.remove(0), std::out_of_range);
}
