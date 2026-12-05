#include <bits/stdc++.h>
#include <benchmark.hpp>
#include <orderedset.hpp>

using namespace std;

int benchmark_orderedsetcontains(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;

	for (;i < 5;) {
		OrderedSetOnBST p = OrderedSetOnBST();
		if (v)
			cout << s << " items: ";
		for (int j = 0; j < s; j++) {
			p.insert(input[j]);
		}
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.contains(j);
			}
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

// using an initial size of s - 1 elements with random values (mod s),
// we measure the time it takes to insert another random value
int benchmark_orderedset_random_inserts(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;

	for (;i < 5;) {
		OrderedSetOnBST p = OrderedSetOnBST();
		if (v)
			cout << s << " items: ";
		for (int j = 0; j < s - 1; j++) {
			p.insert(input[j]);
		}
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

// using an initial size of s - 1 elements from 0 to s - 1 (exclusive)
// we time the time it takes to insert an element with value s - 1
int benchmark_orderedset_sorted_inserts(int s, bool v) {
	int times[5] = {0};
	int i = 0;

	for (;i < 5;) {
		OrderedSetOnBST p = OrderedSetOnBST();
		if (v)
			cout << s << " items: ";
		for (int j = 0; j < s - 1; j++) {
			p.insert(j);
		}
		auto f = [&]() {
			p.insert(s - 1);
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
