#include <stdexcept>
#include <iostream>
#include <orderedset.hpp>

using namespace std;

int OrderedSetOnBST::size() const {
	return bst.size();
}

bool OrderedSetOnBST::insert(int key) {
	try {
		bst.insert(key);
	} catch (invalid_argument &e) {
		return false;
	}
	return true;
}

bool OrderedSetOnBST::contains(int key) const {
	return bst.getNode(key) != nullptr;
}

// throws out_of_range if empty / nonexistant
bool OrderedSetOnBST::remove(int key) {
	if (size() <= 0) {
		return false;
	}

	try {
		bst.remove(key);
	} catch (invalid_argument &e) {
		return false;
	}

	return true;
}

void OrderedSetOnBST::inOrder(void (*visit)(int)) const {
	bst.inOrder(visit);
}

// throws out_of_range if set is empty
int OrderedSetOnBST::min() const {
	Node *n = bst.getHead();
	if (n == nullptr)
		throw out_of_range("no elements in ordered set");

	while (n->left != nullptr)
		n = n->left;

	return n->val;
}

// throws out_of_range if set is empty
int OrderedSetOnBST::max() const {
	Node *n = bst.getHead();
	if (n == nullptr)
		throw out_of_range("no elements in ordered set");

	while (n->right != nullptr)
		n = n->right;

	return n->val;
}
