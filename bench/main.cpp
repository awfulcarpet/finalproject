#include <bits/stdc++.h>
#include <benchmark.hpp>
#include <priorityqueue.hpp>
#include <pq_on_bst.hpp>

using namespace std;


int main() {
	int input_sizes[] = {500, 1000, 2000, 4000, 5000, 7500, 10000, 12500, 15000, 17500, 20000};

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

	// ordered set
	int input_sizes2[] = {250, 500, 750, 1000, 1250, 2500, 3750, 5000, 6250, 7500, 8750, 10000};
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
