#include <cmath>
#include <stdexcept>
#include <iostream>
#include <heap.hpp>

using namespace std;

Heap::~Heap() {
	size = 0;
	cap = 0;
	delete arr;
};

int Heap::parent(int i) {
	return (i - 1) / 2;
}

int Heap::left(int i) {
	return i * 2 + 1;
}
int Heap::right(int i) {
	return i * 2 + 2;
}

// throws out_of_range if the heap is empty
int Heap::peek() const {
	if (size <= 0)
		throw std::out_of_range("no items in heap");
	return arr[0];
}

void Heap::insert(int item) {
	if (size >= cap) {
		doubleArray();
	}

	arr[size++] = item;

	int i = size - 1;
	// a simple log(size) does not work here because of float accuracy not really aligning
	// well with integer casting.  Tested size to not segfault
	int *prev = new int[(int)(log(size)*1.5)];
	int previ = 0;
	while (i != 0 && arr[parent(i)] > arr[i]) {
		int tmp = arr[parent(i)];
		arr[parent(i)] = arr[i];
		arr[i] = tmp;
		prev[previ++] = i;
		i = parent(i);
	}

	// reverse swap operations if a duplicate was detected to fix the heap
	if (arr[parent(i)] == arr[i] && i != 0) {
		size--;
		for (; --previ >= 0; ) {
			int tmp = arr[prev[previ]];
			arr[prev[previ]] = arr[i];
			arr[i] = tmp;
			i = prev[previ];
		}
	}
	delete[] prev;
}

bool Heap::contains(int item) {
	for (int i = 0; i < size; i++) {
		if (arr[i] == item)
			return true;
	}
	return false;
}

// throws out_of_range if heap is empty
int Heap::pop() {
	if (size <= 0)
		throw std::out_of_range("no items in heap");

	int tmp = arr[0];
	size--;

	if (size == 0) {
		return tmp;
	}

	arr[0] = arr[size];

	minheapify(0);

	return tmp;
}

void Heap::minheapify(int i) {
	int l = left(i);
	int r = right(i);

	int s = i;

	if (l < size && arr[l] < arr[s])
		s = l;
	if (r < size && arr[r] < arr[s])
		s = r;

	if (s != i) {
		int tmp = arr[i];
		arr[i] = arr[s];
		arr[s] = tmp;
		minheapify(s);
	}
}

int Heap::get_size() const {
	return size;
}

void Heap::print() const {
	for (int i = 0; i < size; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;
}

void Heap::doubleArray() {
	int *new_arr = new int[cap * 2];
	for (int i = 0; i < cap; i++) {
		new_arr[i] = arr[i];
	}

	delete[] arr;
	arr = new_arr;
	cap = cap * 2;
}
