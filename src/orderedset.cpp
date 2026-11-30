#include <stdexcept>
#include <iostream>
#include <orderedset.hpp>

using namespace std;

int OrderedSet::size() const {
	return bst.size();
}

bool OrderedSet::insert(int key) {
	try {
		bst.insert(key);
	} catch (invalid_argument &e) {
		return false;
	}
	return true;
}

bool OrderedSet::contains(int key) const {
	return bst.getNode(key) != nullptr;
}

bool OrderedSet::remove(int key) {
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

void OrderedSet::inOrder(void (*visit)(int)) const {
	bst.inOrder(visit);
}
