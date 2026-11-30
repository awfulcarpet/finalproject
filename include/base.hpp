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
    bool insert(int key);     // false if already present
    bool contains(int key) const;
    bool remove(int key);     // false if absent
    int  min() const;
    int  max() const;
    void inOrder(void (*visit)(int)) const;
    int  size() const;
    ~OrderedSet();
};
