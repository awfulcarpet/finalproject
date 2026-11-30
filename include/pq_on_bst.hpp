#include <bst.hpp>
class PQOnBST {            // min-priority queue of ints
public:
    void insert(int key);
    int  peekMin() const;
    int  extractMin();
    int  size() const;
    // ~PriorityQueue(); // not needed
private:
	BST bst;
};
