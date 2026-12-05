#ifndef PQBST_H
#define PQBST_H

#include <stdexcept>
#include <iostream>
#include <pq_on_bst.hpp>

using namespace std;

void PQOnBST::insert(int key) {
	try {
		bst.insert(key);
	} catch(invalid_argument &e){};
}

// throws out_of_range if empty
int PQOnBST::peekMin() const {
	if (size() <= 0)
		throw out_of_range("no items in BST priorityqueue");
	const Node *n = bst.getHead();
	while (n->left != nullptr)
		n = n->left;
	return n->val;
}

// throws out_of_range if empty
int PQOnBST::extractMin() {
	if (size() <= 0)
		throw out_of_range("no items in BST priorityqueue");
	int val = peekMin();
	bst.remove(val);
	return val;
}

int PQOnBST::size() const {
	return bst.size();
}
#endif
