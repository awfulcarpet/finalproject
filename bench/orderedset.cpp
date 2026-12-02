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

int benchmark_orderedset_random_inserts(int *input, int s, bool v) {
	int times[5] = {0};
	int i = 0;

	for (;i < 5;) {
		OrderedSetOnBST p = OrderedSetOnBST();
		if (v)
			cout << s << " items: ";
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

int benchmark_orderedset_sorted_inserts(int s, bool v) {
	int times[5] = {0};
	int i = 0;

	for (;i < 5;) {
		OrderedSetOnBST p = OrderedSetOnBST();
		if (v)
			cout << s << " items: ";
		auto f = [&]() {
			for (int j = 0; j < s; j++) {
				p.insert(j);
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
