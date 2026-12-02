int bench(std::function<void()> f, int timeout);
int benchmark_orderedsetcontains(int *input, int s, bool v);
int benchmark_orderedset_sorted_inserts(int s, bool v);
int benchmark_orderedset_random_inserts(int *input, int s, bool v);
double med(int arr[], int len);
int *generate(int n);
