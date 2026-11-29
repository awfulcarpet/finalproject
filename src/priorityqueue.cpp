#include <stdexcept>
#include <iostream>
#include <priorityqueue.hpp>

using namespace std;

void PriorityQueue::insert(int key) {
	heap.insert(key);
}

int PriorityQueue::peekMin() {
	return heap.peek();
}

int PriorityQueue::extractMin() {
	return heap.pop();
}

int PriorityQueue::size() {
	return heap.get_size();
}
