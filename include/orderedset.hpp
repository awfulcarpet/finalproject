#include <base.hpp>
#include <bst.hpp>

class OrderedSetOnBST : public OrderedSet {               // set of distinct ints, kept in order
public:
    bool insert(int key);     // false if already present
    bool contains(int key) const;
    bool remove(int key);     // false if absent
    int  min() const;
    int  max() const;
    void inOrder(void (*visit)(int)) const;
    int  size() const;
private:
	BST bst;
};

