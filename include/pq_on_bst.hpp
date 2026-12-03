#include <base.hpp>
#include <bst.hpp>

class PQOnBST : public PriorityQueue {            // min-priority queue of ints
public:
    void insert(int key) override;
    int  peekMin() const override;
    int  extractMin() override;
    int  size() const override;
private:
	BST bst;
};
