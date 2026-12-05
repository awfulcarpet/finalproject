#include <bits/stdc++.h>
#include <benchmark.hpp>

using namespace std;

// we create a new thread so that we can throw away the thread in the case that it times out
// in each thread, we call a timeing function that only times the execution time of the function
int bench(function<void()> f, int timeout) {
	// modified from https://stackoverflow.com/questions/40550730/how-to-implement-timeout-for-function-in-c	(void)f;
	mutex m;
	condition_variable c;
	int ret = 0;
	thread t([&]() {
			auto start = std::chrono::steady_clock::now();
			f();
			auto end = std::chrono::steady_clock::now();
			ret = chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
			c.notify_one();
	});
	t.detach();

	unique_lock<mutex> l(m);
	if (c.wait_for(l, chrono::seconds(timeout)) == cv_status::timeout) {
		return -1;
	}

	return ret;
}

double med(int arr[], int len) {
	sort(arr, arr+len);

	if (len % 2 == 0)
		return (arr[len / 2] + arr[(len - 1) / 2]) / 2.0;

	return arr[len / 2];
}

// generates a distinct random array by randomly swapping values
int *generate(int n) {
	int *input = new int[n];
	for (int i = 0; i < n; i++) {
		input[i] = i;
	}

	srand(1796266371);
	for (int i = 0; i < n * 30; i++) {
		int i1 = rand() % n;
		int i2 = rand() % n;
		int tmp = input[i1];
		input[i1] = input[i2];
		input[i2] = tmp;
	}
	return input;
}

