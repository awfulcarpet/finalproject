#include <heap.hpp>
class PriorityQueue : public Heap {            // min-priority queue of ints
public:
    void insert(int key);
    int  peekMin();
    int  extractMin();
    int  size();
    // ~PriorityQueue(); // This is not required as the deconstructor for heap is automatically called
private:
	Heap heap;
};
