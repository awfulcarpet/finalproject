#include <stdexcept>
#include <iostream>
#include <priorityqueue.hpp>

using namespace std;

void PriorityQueue::insert(int key) {
	if (heap.contains(key))
		return;
	heap.insert(key);
}

int PriorityQueue::peekMin() const {
	return heap.peek();
}

int PriorityQueue::extractMin() {
	return heap.pop();
}

int PriorityQueue::size() const {
	return heap.get_size();
}
