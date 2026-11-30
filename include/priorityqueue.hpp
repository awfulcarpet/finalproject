#include <base.hpp>
#include <heap.hpp>

class PQOnHeap : public PriorityQueue {            // min-priority queue of ints
public:
    void insert(int key);
    int  peekMin() const;
    int  extractMin();
    int  size() const;
private:
	Heap heap;
};
