#include <bits/stdc++.h>
#include <benchmark.hpp>
#include <priorityqueue.hpp>
#include <pq_on_bst.hpp>

using namespace std;

int benchmark_pqonheap_input_sorted(int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.insert(j);
			}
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

int benchmark_pqonbst_input_sorted(int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnBST p = PQOnBST();
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.insert(j);
			}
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

int benchmark_pqonheap_input_random(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		if (v)
			cout << "random input: " << s << " items: ";
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.insert(input[j]);
			}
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

int benchmark_pqonbst_input_random(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnBST p = PQOnBST();
		if (v)
			cout << "random input: " << s << " items: ";
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.insert(input[j]);
			}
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

int benchmark_pqonheap_input_extract(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;
	for (;i < 5;) {
		PQOnHeap p = PQOnHeap();
		if (v)
			cout << "mixed extract/insert: " << s << " items: ";
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				if (input[j] % 17 == 0 && p.size() > 0)
					p.extractMin();
				else
					p.insert(input[j]);
			}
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
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				if (input[j] % 17 == 0 && p.size() > 0)
					p.extractMin();
				else
					p.insert(input[j]);
			}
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
	int input_sizes[] = {500, 1000, 5000, 10000};

	cout << "Priority Queue Benchmarks" << endl;
	int *inputs = generate(input_sizes[3]);

	// sorted input
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_sorted(s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnHeap sorted insert", s);
		t = benchmark_pqonbst_input_sorted(s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnBST sorted insert", s);
	}

	// random input
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_random(inputs, s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnHeap random insert", s);
		t = benchmark_pqonbst_input_sorted(s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnBST random insert", s);

	}

	// mixed
	for (int s : input_sizes) {
		int t = benchmark_pqonheap_input_extract(inputs, s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnHeap mixed insert/extractMin", s);
		t = benchmark_pqonbst_input_extract(inputs, s, false);
		printf("median time: %10dus %s: %d items\n", t, "PQOnBST mixed insert/extractMin", s);

	}

	delete[] inputs;
	// ordered set
	cout << "Ordered Set Benchmarks" << endl;
	int input_sizes2[] = {500, 1000, 5000, 10000};
	int *inputs2 = generate(input_sizes2[3]);

	for (int s : input_sizes2) {
		int t = benchmark_orderedset_sorted_inserts(s, false);
		printf("median time: %10dus %s: %d items\n", t, "OrderedSet Sorted Insert", s);
	}

	for (int s : input_sizes2) {
		int t = benchmark_orderedset_random_inserts(inputs2, s, false);
		printf("median time: %10dus %s: %d items\n", t, "OrderedSet Random Insert", s);
	}

	for (int s : input_sizes2) {
		int t = benchmark_orderedsetcontains(inputs2, s, false);
		printf("median time: %10dus %s: %d items\n", t, "OrderedSet Contains-heavy", s);
	}
	delete[] inputs2;

	return 0;
};
