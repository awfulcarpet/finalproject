#include <bits/stdc++.h>
#include <benchmark.hpp>

using namespace std;

void example() {
	cout << "hello world" << endl;
}

int main() {
	if (bench(example, 60))
		cout << "timed out" << endl;
	return 0;
};
