#include <stdexcept>
#include <iostream>
#include <priorityqueue.hpp>

using namespace std;

void PQOnHeap::insert(int key) {
	if (heap.contains(key))
		return;
	heap.insert(key);
}

int PQOnHeap::peekMin() const {
	return heap.peek();
}

int PQOnHeap::extractMin() {
	return heap.pop();
}

int PQOnHeap::size() const {
	return heap.get_size();
}
