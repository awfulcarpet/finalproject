#include <stdexcept>
#include <heap.hpp>

using namespace std;

Heap::~Heap() {
	size = 0;
	cap = 0;
	delete arr;
};

int Heap::get_size() {
	return size;
}

int Heap::peek() {
	if (size <= 0)
		throw std::out_of_range("no items in heap");
	return arr[0];
}
