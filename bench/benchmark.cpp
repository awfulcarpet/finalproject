#include <bits/stdc++.h>
#include <benchmark.hpp>

using namespace std;

int bench(function<void()> f, int timeout) {
	// modified from https://stackoverflow.com/questions/40550730/how-to-implement-timeout-for-function-in-c	(void)f;
	mutex m;
	condition_variable c;
	int ret = 0;
	thread t([&]() {
			auto start = std::chrono::steady_clock::now();
			f();
			auto end = std::chrono::steady_clock::now();
			ret = chrono::duration_cast<std::chrono::microseconds>(end - start).count();
			c.notify_one();
	});
	t.detach();

	unique_lock<mutex> l(m);
	if (c.wait_for(l, chrono::seconds(timeout)) == cv_status::timeout) {
		return -1;
	}

	cout << "took " << ret << "us" << endl;

	return 0;
}
