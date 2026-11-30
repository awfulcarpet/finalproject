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
