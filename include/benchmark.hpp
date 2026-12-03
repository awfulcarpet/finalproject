int bench(std::function<void()> f, int timeout);
int benchmark_orderedsetcontains(int *input, int s, bool v);
int benchmark_orderedset_sorted_inserts(int s, bool v);
int benchmark_orderedset_random_inserts(int *input, int s, bool v);
double med(int arr[], int len);
int *generate(int n);

int benchmark_pqonheap_input_sorted(int s, bool v);
int benchmark_pqonbst_input_sorted(int s, bool v);
int benchmark_pqonheap_input_random(int *input, int s, bool v);
int benchmark_pqonbst_input_random(int *input, int s, bool v);
int benchmark_pqonheap_input_extract(int *input, int s, bool v); 
int benchmark_pqonbst_input_extract(int *input, int s, bool v);
