class Heap {            // min-priority queue of ints
public:
	Heap() {
		size = 0;
		cap = 1;
		arr = new int[1];
	}
	int peek() const;
	void insert(int item);
	int pop();
	int get_size() const;
	void print() const;
	bool contains(int key);
    ~Heap();

private:
	int parent(int i);
	int left(int i);
	int right(int i);
	void minheapify(int i);
	void doubleArray();
	int *arr;
	int size;
	int cap;
};
