#ifndef BASE_H
#define BASE_H
class PriorityQueue {            // min-priority queue of ints
public:
    virtual void insert(int key) = 0;
    virtual int  peekMin() const = 0;
    virtual int  extractMin() = 0;
    virtual int  size() const = 0;
    virtual ~PriorityQueue() {};
};

class OrderedSet {               // set of distinct ints, kept in order
public:
    virtual bool insert(int key) = 0;     // false if already present
    virtual bool contains(int key) const = 0;
    virtual bool remove(int key) = 0;     // false if absent
    virtual int  min() const = 0;
    virtual int  max() const = 0;
    virtual void inOrder(void (*visit)(int)) const = 0;
    virtual int  size() const = 0;
    virtual ~OrderedSet() {};
};
#endif
