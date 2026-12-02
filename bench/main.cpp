#include <bits/stdc++.h>
#include <benchmark.hpp>
#include <priorityqueue.hpp>

using namespace std;
double med(int arr[], int len) {
	sort(arr, arr+len);

	if (len % 2 == 0)
		return (arr[len / 2] + arr[(len - 1) / 2]) / 2.0;

	return arr[len / 2];
}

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

int main() {
	int input_sizes[] = {500, 10000, 20000, 700000};

	// sorted input
	for (int s : input_sizes) {
		cout << "PQOnHeap sorted insert: ";
		int t = benchmark_pqonheap_input_sorted(s, false);
		cout << s << " items: " << "median time: " << t << "us" << endl;
	}

	// random input
	for (int s : input_sizes) {
		int *inputs = new int[s];

		srand(time(0));
		for (int i = 0; i < s; i++) {
			inputs[i] = rand() % 100;
		}

		cout << "PQOnHeap random insert: ";
		int t = benchmark_pqonheap_input_random(inputs, s, false);
		cout << s << " items: " << "median time: " << t << "us" << endl;

		delete[] inputs;
	}

	return 0;
};
