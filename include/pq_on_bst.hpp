#include <base.hpp>
#include <bst.hpp>

class PQOnBST : public PriorityQueue {            // min-priority queue of ints
public:
    void insert(int key);
    int  peekMin() const;
    int  extractMin();
    int  size() const;
private:
	BST bst;
};
