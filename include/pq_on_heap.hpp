#include <base.hpp>
#include <heap.hpp>

class PQOnHeap : public PriorityQueue {            // min-priority queue of ints
public:
    void insert(int key) override;
    int  peekMin() const override;
    int  extractMin() override;
    int  size() const override;
private:
	Heap heap;
};
