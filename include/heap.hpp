class Heap {            // min-priority queue of ints
public:
	Heap() {
		size = 0;
		cap = 1;
		arr = new int[1];
	}
	int pop();
	int peek();
	void insert(int item);
    int  get_size();
    ~Heap();
private:
	void minheapify(int key);
	int *arr;
	int size;
	int cap;
};
