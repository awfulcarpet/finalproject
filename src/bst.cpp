#include <stdexcept>
#include <iostream>
#include <bst.hpp>

using namespace std;

void deconstructorHelper(Node *n) {
	if (n == nullptr)
		return;

	deconstructorHelper(n->left);
	deconstructorHelper(n->right);

	delete n;
	n = nullptr;
}

BST::~BST() {
	deconstructorHelper(head);
}

Node * insertHelper(Node *n, Node *i) {
	if (n == nullptr) {
		return i;
	}

	if (n->val <= i->val) {
		n->right = insertHelper(n->right, i);
	}

	if (n->val > i->val) {
		n->left = insertHelper(n->left, i);
	}

	return n;
}

void BST::insert(int key) {
	Node *n = new Node(key, nullptr, nullptr);
	_size++;
	if (head == nullptr) {
		head = n;
		return;
	}

	head = insertHelper(head, n);
}

Node *getNodeHelper(Node *n, int val) {
	if (n == nullptr) {
		return nullptr;
	}

	if (n->val == val)
		return n;

	if (n->val < val)
		return getNodeHelper(n->right, val);

	if (n->val > val)
		return getNodeHelper(n->left, val);

	return nullptr;
}

Node *BST::getNode(int val) {
	return getNodeHelper(head, val);
}

void BST::remove(int val) {
	if (head == nullptr)
		throw std::out_of_range("no items in BST");
	_size--;

	(void)val;
}


int BST::size() {
	return _size;
}
