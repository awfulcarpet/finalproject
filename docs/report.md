# Final Project Report
## Implementations
### Heap
The heap class is composed of an internal dynamic array, in which any insert operation
can double the capacity of the array, and insert into the array as to preserve
the property that for every item in the array, its left and right child 
(at index 2i + 1 and 2i + 2) are greater than the parent, which is the invarient of
a heap data structure. There are no duplicate elements.
### BST
The bst class is composed of an internal head node which contains pointers to 
two other nodes.  It contains the invarient that each node under the left child is less than
the parent and every node under the right child is greater than the parent.  There are
no duplicate elements.
### Ordered Set
The OrderedSetOnBST class extends the OrderedSet class, with a private bst instance variable
as well.  The majority of operations are done by simply calling bst methods, such as 
bst.insert (with the additional error handling/ignoring) for insertion, bst.getNode for OrderedSetOnBst::contains,
bst.remove for removal (also with error ignoring), and bst.inOrder for inOrder function call.
The two non-trivial implementations are the min and max methods, which both get the head
of the internal BST class, and does a traversal to the left or right most elements for min and max
values respectively.
### Priority Queue (Heap)
The PQOnHeap class extends the PriorityQueue class, and uses an additional internal
heap instance variable.  It implements a Priority Queue, containing the invarient that
each element in the heap is smaller than its direct left and right children.
It is implemented by only directly calling the methods defined in the heap class, 
mainly, ```heap.insert()```, ```heap.peek()```, ```heap.pop()```, and ```heap.get_size()```;
For example, for a step-by-step run of ```PQOnHeap::insert```, we make a
call to ```heap.insert(key)```.  The run inside of ```heap.insert(key)``` is shown below:
```c
void Heap::insert(int item) {
	if (size >= cap) {
		doubleArray();
	}

	arr[size++] = item;

	int i = size - 1;
	int *prev = new int[(int)(log(size)*1.5)];
	int previ = 0;
	while (i != 0 && arr[parent(i)] > arr[i]) {
		int tmp = arr[parent(i)];
		arr[parent(i)] = arr[i];
		arr[i] = tmp;
		prev[previ++] = i;
		i = parent(i);
	}

	if (arr[parent(i)] == arr[i] && i != 0) {
		size--;
		for (; --previ >= 0; ) {
			int tmp = arr[prev[previ]];
			arr[prev[previ]] = arr[i];
			arr[i] = tmp;
			i = prev[previ];
		}
	}
	delete[] prev;
}

void Heap::doubleArray() {
	int *new_arr = new int[cap * 2];
	for (int i = 0; i < cap; i++) {
		new_arr[i] = arr[i];
	}

	delete[] arr;
	arr = new_arr;
	cap = cap * 2;
}
```
First, we check if the internal array of the heap class contains as many elements as it can hold.
If so, we make a call to doubleArray.  Inside doubleArray, we first allocate a new
array int buffer with twice the original capacity and copy every element in the old
array to it, and delete the old array: a O(n) time complexity operation, 
incurring a O(n*2) space allocation.

Going back to ```heap.insert(item)```, we then append our new item to the end of our internal array,
and fix the array to adhere to the heap's invarient property.  To fix, we create
a loop that exits only when we reach the front of the array (minimum element) or find an element
that satisfies the heap invarient.  For each step, we compare our current element
and its parent, swapping them if it doesn't follow the heap invarient.  This way,
we make sure that the current element is always greater than the parent if it has one.
In addition, we store in log n * 1.5 element array, the indices of each swap.  This
is used in the case when we find that our element we attempted to insert was already existant
in the heap, violating our use case that a duplicate element is a noop.

Once we have finished our first while loop, we have either inserted our new element
in its correct position and have a valid heap, or we have found a duplicate element
and exited early with a broken heap.  In the former case, we simply deallocate our
previously allocated ```prev``` array and exit the method.  In the case we have a broken
heap and a duplicate element, we repair the heap by reversing our swaps in a separate loop.
The reason this is done in a separate loop and requires a separate array to store previous
swap locations is because parent(i) is not an injective function, as both the left and right
child have the same parent.  We then deallocate the ```prev``` array and exit with a 
valid heap.

Overall, the ```heap.insert(item)``` method has a O(n) time complexity in the case of a
internal array reallocation, and a O(log n) time complexity without as we do 2 log (n) operations.
For space complexity, we currently have O(n), as we allocate in the worst case n*2 + 1.5*log(n) amount
of memory, n*2 for the internal array, and a temporary 1.5*log(n) element array for dealing with duplicate values.

### PriorityQueue (BST)
The PQOnBST class implements a PriorityQueue using a BST. Specifically, it still follows
the invariant that each element that is extracted is the minimum value in the data structure.
For the BST variant of the PriorityQueue, we also have the additional variant that the internal
BST contains nodes that are recursively greater than each left child, and recursively smaller than the right child.
For mapping the BST to the PriorityQueue, the insert method is implemented using simply a call to bst.insert, which is a O(log n) operation.
For peekMin, we first get the root of the BST and perform a leftward traversal to the left most
leaf in the BST to obtain the lowest value.
For extractMin, we call the class's peekMin to obtain the minimum value and call bst.remove on this value.
Although this could have been optimized if we did the search and deletion in the same
traversal, as we only have a read-only copy of the BST, and can only modify it with the BST's methods,
we are forced to traverse the BST twice: once for finding the minimum value, and once for traversing to the same position again
to delete it.

## Shining and Failing of Each Structure
For the BST based PQ, one real-world application where it might possibly be acceptable
to use would be if the input data was extremely random, the BST was extremely balanced (such as by using a RBTree),
and there was a need to 
constantly look at the items in the Priority Queue Sorted.  One example could be 
a IT task list, which lists and shows tasks sorted priority and removes the highest priority task
to have the team/person work on next.  This would work better than the heap based
PQ as a heap based PQ requires a O(n) operation to find elements while a balanced
BST only requires a O(log n) operation.

One application where a BST Based PQ would be a disaster is when implementing a 
task scheduler which extracts the next task to run on the CPU.  As this operation
happens with relatively low n, but with a very high frequency of inserts/extractions,
in addition, to very close together priorities, would make the BST more likely to become
very unbalanced.  In addition, the constant insertion/extractions will cause a lot of
calls to memory allocation and deallocation which is very expensive compared to simply 
writing data to already allocated array space.


## Limitations & Future Work
One limitation to the BST-based PQ is that when doing many roughly-sorted (in any direction)
inserts, the BST performs terribly as it is severly unbalanced, producing closer to a linked list than a tree.  As such, when using a
more balanced BST (such as a red-black tree), it could possibly improve the runtime of the BST based PQ near O(log n).
However, even still, the fact that the heap is a contiguously allocated array likely
causes it to perform better than a BST as caching and other lower level CPU/OS optimizations
make memory read/writes significantly faster for an array than the BST's randomly located elements.

Another thing to note is that initially, the heap is initialized with only a capacity of 1, requiring
many resizes for the first initial inserts, calling many O(n) operations.  Although as n grows, the need
for reallocation decreases, a balanced BST could still beat a heap if it was inserting an element
such that the size of the PQ was a power of 2.  As such, if we initially allocate a greater
initial capacity, it would likely make the heap based PQ perform even better than the BST.
