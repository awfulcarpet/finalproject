struct Node {
	int val;
	struct Node *left;
	struct Node *right;

	Node(int val, Node *l = nullptr, Node *r = nullptr) {
		this->val = val;
		this->left = l;
		this->right = r;
	}
};

class BST {
public:
	BST() {
		_size = 0;
		head = nullptr;
	}
	~BST();
	void insert(int val);
	void remove(int val);
	Node* getNode(int val) const;
	int size() const;
	void inOrder(void (*visit)(int)) const;
	Node* getHead() const;
private:
	int _size;
	Node *head;
};
