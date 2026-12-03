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

int main() {
	int input_sizes[] = {100, 500, 2000, 10000};

	cout << "title,items,median time(ns)" << endl;
	int *inputs = generate(input_sizes[3]);

	// sorted input
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_sorted(s, false);
		printf("%s,%d,%d\n", "PQOnHeap sorted insert", s, t);
	}
	for (int s : input_sizes) {
		int t = benchmark_pqonbst_input_sorted(s, false);
		printf("%s,%d,%d\n", "PQOnBST sorted insert", s, t);
	}

	// random input
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_random(inputs, s, false);
		printf("%s,%d,%d\n", "PQOnHeap random insert", s, t);
	}

	for (int s : input_sizes) {
		int t = benchmark_pqonbst_input_sorted(s, false);
		printf("%s,%d,%d\n", "PQOnBST random insert", s, t);
	}

	// mixed
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_extract(inputs, s, false);
		printf("%s,%d,%d\n", "PQOnHeap mixed insert/extractMin", s, t);
	}
	for (int s : input_sizes) {
		int t = benchmark_pqonbst_input_extract(inputs, s, false);
		printf("%s,%d,%d\n", "PQOnBST mixed insert/extractMin", s, t);
	}

	return 0;

	// ordered set
	int input_sizes2[] = {500, 1000, 5000, 10000};
	int *inputs2 = generate(input_sizes2[3]);

	for (int s : input_sizes2) {
		int t = benchmark_orderedset_sorted_inserts(s, false);
		printf("%s,%d,%d\n", "OrderedSet Sorted Insert", s, t);
	}

	for (int s : input_sizes2) {
		int t = benchmark_orderedset_random_inserts(inputs2, s, false);
		printf("%s,%d,%d\n", "OrderedSet Random Insert", s, t);
	}

	for (int s : input_sizes2) {
		int t = benchmark_orderedsetcontains(inputs2, s, false);
		printf("%s,%d,%d\n", "OrderedSet Contains-heavy", s, t);
	}
	delete[] inputs2;
	delete[] inputs;

	return 0;
};
