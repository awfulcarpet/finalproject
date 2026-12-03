#include <bits/stdc++.h>
#include <benchmark.hpp>
#include <priorityqueue.hpp>
#include <pq_on_bst.hpp>

using namespace std;

// using an initial size of s - 1 elements from 0 to s - 1 (exclusive)
// we time the time it takes to insert an element with value s - 1
int benchmark_pqonheap_input_sorted(int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		for (int j = 0; j < s - 1; j++) {
			p.insert(j);
		}
		auto f = [&]() {
			p.insert(s - 1);
		};
		if (v)
			cout << "sorted input: " << s << " items: ";
		int t = bench(f, 60);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}

// using an initial size of s - 1 elements from 0 to s - 1 (exclusive)
// we time the time it takes to insert an element with value s-1
int benchmark_pqonbst_input_sorted(int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnBST p = PQOnBST();
		for (int j = 0; j < s - 1; j++) {
			p.insert(j);
		}
		auto f = [&]() {
			p.insert(s - 1);
		};
		if (v)
			cout << "sorted input: " << s << " items: ";
		int t = bench(f, 60);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}

// using an initial size of s - 1 elements with random values (mod s),
// we measure the time it takes to insert another random value
int benchmark_pqonheap_input_random(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		for (int j = 0; j < s - 1; j++) {
			p.insert(input[j]);
		}
		if (v)
			cout << "random input: " << s << " items: ";
		auto f = [&]() {
			p.insert(input[s - 1]);
		};
		int t = bench(f, 5);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}

// using an initial size of s - 1 elements with random values (mod s),
// we measure the time it takes to insert another random value
int benchmark_pqonbst_input_random(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnBST p = PQOnBST();
		for (int j = 0; j < s - 1; j++) {
			p.insert(input[j]);
		}
		if (v)
			cout << "random input: " << s << " items: ";
		auto f = [&]() {
			p.insert(input[s - 1]);
		};
		int t = bench(f, 60);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}


// using a precomputed random input, we insert 4 elements, alternating between
// insert and extraction
int benchmark_pqonheap_input_extract(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		if (v)
			cout << "mixed extract/insert: " << s << " items: ";
		for (int j = 0; j < s - 4; j++) {
			p.insert(input[j]);
		}
		auto f = [&]() {
			p.insert(input[s - 4]);
			p.extractMin();
			p.insert(input[s - 2]);
			p.extractMin();
		};
		int t = bench(f, 60);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}

int benchmark_pqonbst_input_extract(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnBST p = PQOnBST();
		if (v)
			cout << "mixed extract/insert: " << s << " items: ";
		for (int j = 0; j < s - 4; j++) {
			p.insert(input[j]);
		}
		auto f = [&]() {
			p.insert(input[s - 4]);
			p.extractMin();
			p.insert(input[s - 2]);
			p.extractMin();
		};
		int t = bench(f, 60);
		if (t <= 0) {
			if (v)
				cout << "timeout" << endl;
			continue;
		}
		times[i++] = t;
	}
	return med(times, i);
}
