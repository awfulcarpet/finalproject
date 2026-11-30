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

	if (n->val == i->val) {
		delete i;
		throw invalid_argument("item already exists in bst");
	}

	if (n->val < i->val) {
		n->right = insertHelper(n->right, i);
	}

	if (n->val > i->val) {
		n->left = insertHelper(n->left, i);
	}

	return n;
}

// throws invalid_argument if key already exists
void BST::insert(int key) {
	Node *n = new Node(key, nullptr, nullptr);

	if (head == nullptr) {
		_size++;
		head = n;
		return;
	}

	head = insertHelper(head, n);
	_size++;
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

// returns Node * or nullptr if does not exist
Node *BST::getNode(int val) const {
	return getNodeHelper(head, val);
}

Node *removeNodeHelper(Node *n, int val) {
	if (n == nullptr) {
		throw std::invalid_argument("item does not exist");
		return nullptr;
	}

	if (n->val == val) {
		if (n->right == nullptr) {
			Node *tmp = n->left;
			delete n;
			return tmp;
		}
		if (n->left == nullptr) {
			Node *tmp = n->right;
			delete n;
			return tmp;
		}

		Node *s = n->right;
		while (s->left != nullptr) {
			s = s->left;
		}
		n->val = s->val;
		n->right = removeNodeHelper(n->right, s->val);
		return n;
	}

	if (n->val < val) {
		n->right = removeNodeHelper(n->right, val);
		return n;
	}

	if (n->val > val) {
		n->left = removeNodeHelper(n->left, val);
		return n;
	}

	return n;
}

// throws either out_of_range for empty bst or invalid_argument for nonexistant removal
void BST::remove(int val) {
	if (head == nullptr)
		throw std::out_of_range("no items in BST");

	_size--;
	head = removeNodeHelper(head, val);
}


int BST::size() const {
	return _size;
}

void inOrderHelper(Node *n, void (*visit)(int)) {
	if (n == nullptr)
		return;

	inOrderHelper(n->left, visit);
	visit(n->val);
	inOrderHelper(n->right, visit);
}

void BST::inOrder(void (*visit)(int)) const {
	inOrderHelper(head, visit);
}

Node *BST::getHead() const {
	return head;
}
