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

## Predictions
All values of n are the number of elements already in the Priority Queue/OrderedSet
| Implementation       | Operation/Method | Time Complexity | Justification |
| -------------------- | ---------------- | --------------- | ------------- |
| PQ using Heap        | peekMin          | O(1)            | The heap stores the start of the PQ, in which looking up the first element is as trivial as seeing what the pointer points to. |
| PQ using Heap        | extractMin       | O(log(n))       | Removing the root instantiate a bubbling down of the last element in the array of the heap, requiring log(n) comparisons/swaps to satisfy the heap invarient |
| PQ using Heap        | insert           | O(log(n))       | Inserting an element using a heap in the worst case being the item being smaller than all elements requires comparing against height of head number of elements as we bubble the item all the way up to the root |
| PQ using Heap        | size             | O(1)            | The heap already contains the size publically accesible (assuming this because include/ is not published) |
| PQ using Heap        | ~PriorityQueue   | O(1)            | The Heap deconstructor only needs to delete an array which only needs to call delete |
| PQ using BST         | peekMin          | O(log(n))       | We require searching down the left side of the BST, which requires log(n) operations |
| PQ using BST         | extractMin       | O(log(n))       | We require a O(log(n)) search on a balanced BST to the minimum node to delete from |
| PQ using BST         | insert           | O(log(n))       | We require a O(log(n)) search on a balanced BST to find the position of insert|
| PQ using BST         | size             | O(1)            | The BST already contains the size publically accesible (assuming this because include/ is not published) |
| PQ using BST         | ~PriorityQueue   | O(1)            | The Heap deconstructor only needs to delete an array which only needs to call delete |
| OrderedSet using BST | insert           | O(log(n))       | inserting in a balanced BST requires log(n) comparisons to find the location of insertion |
| OrderedSet using BST | contains         | O(log(n))       | Searching in a balanced BST requires log(n) comparisons |
| OrderedSet using BST | remove           | O(log(n))       | For a balanced BST, we require at most log(n) operations (finding and reordering after deletion) |
| OrderedSet using BST | min              | O(log(n))       | For a balanced BST, we require at most log(n) operations to reach the left most leaf |
| OrderedSet using BST | min              | O(log(n))       | For a balanced BST, we require at most log(n) operations to reach the right most leaf |
| OrderedSet using BST | inOrder          | O(n)            | We must visit each node starting from that node to count / do an operation on each order; We are simply doing a in order traversal of the entire BST |
| OrderedSet using BST | size             | O(n) or O(1)    | A BST doesn't keep track of its size so we must traverse and count each node, unless we keep track of this for every insert/deletion we do | 
| OrderedSet using BST | ~OrderedSet      | O(n)            | We require freeing every pointer in the BST, meaning we have to visit every node |

| Data Structure       | Method | Winner | Justification |
| -------------------- | ------ | -------| ---------     | 
| Priority Queue                 | peekMin| Heap   | Heap's peekMin is a constant operation as it is a memory read from the first element of the internal array while a balanced BST has to do a traversal to the leftmost leaf |
| Priority Queue                 | extractMin| Heap   | While both a heap and balanced BST operate with O(log(n)) operations, the heap only access a contiguous location in memory, which is much faster than a BST which accesses new and random places in memory |
| Priority Queue                 | insert | Heap   | While both a heap and balanced BST operate with O(log(n)) operations, the heap only approaches worst case run time when we insert a new minimum value, while a Balanced BST approaches worst case time complexity more often as it does so in either direction: a new minimum or maximum value |

## Results
### Workload of Sorted Insert in a PriorityQueue
The time for a single insert of the value n in
a priority queue already containing n elements 0-n (exclusive).
![PriorityQueue Sorted Insert Time Complexity Graph](../public/pq_sorted.png)
```
title,items,median time(ns)
PQOnHeap sorted insert,500,1502
PQOnHeap sorted insert,1000,451
PQOnHeap sorted insert,2000,441
PQOnHeap sorted insert,4000,511
PQOnHeap sorted insert,5000,531
PQOnHeap sorted insert,7500,481
PQOnHeap sorted insert,10000,420
PQOnHeap sorted insert,12500,752
PQOnHeap sorted insert,15000,411
PQOnHeap sorted insert,17500,612
PQOnHeap sorted insert,20000,331
PQOnBST sorted insert,500,4047
PQOnBST sorted insert,1000,19657
PQOnBST sorted insert,2000,47038
PQOnBST sorted insert,4000,93275
PQOnBST sorted insert,5000,113964
PQOnBST sorted insert,7500,203651
PQOnBST sorted insert,10000,242444
PQOnBST sorted insert,12500,315911
PQOnBST sorted insert,15000,385191
PQOnBST sorted insert,17500,450032
PQOnBST sorted insert,20000,548748
```
As seen in the graph, we see that unexpectidly, the graph for the BST-based PQ performed with a roughly, O(n) time complexity, while still expectedly losing to the heap implementation.
This can be explained by the fact that the fact that we inserted in sorted order meant that each new node in the BST was on the right child, forming a linked list, requiring O(n) operations to 
insert a new element.  The difference between predictions and results arises from the fact that the assumption on the BST, the fact that it was balanced, was not met.
One surprise is the fact that there are some spikes in the otherwise constant graph.
We can see some resemblence of a O(n) operation between the spikes in the heap graph.  This can be explained by the fact that the prediction table doesn't account for the requirement
to expand an array when it reaches capacity.  As such, we see that there are spikes in runtime in input sizes of magnitude 2.  Otherwise, we see that insertion for the Heap is constant time as it only
takes one comparison to see that the heap invarient is not violated when inserting a new maximum element.
We can also see that even before accounting for asymptotic analysis, that a BST has a very high constant factor in its operation.  This is likely accounted for by the fact that
the BST works by allocating and accessing memory locations in random places in memory, which often evades the CPU's attempts at caching and doesn't benefit much from 
memory alignment.  As for the heap based priority queue, the fact that the data is in a contiguous place in memory likely allows for easier caching by the CPU and likely benefits
from memory alignment (elements in aligned areas (architecture-specific multiples) of memory are much faster to access for the CPU).

### Workload of Random Insert in a PriorityQueue
The time for a single insert of a distinct random value in 
a priority queue already containing n random elements. The elements are all shared between the n
elements (For example, an input size of 30 and 50 will share the first 30 elements).
![PriorityQueue Random Insert Time Complexity Graph](../public/pq_random.png)
```
title,items,median time(ns)
PQOnHeap random insert,500,3196
PQOnHeap random insert,1000,441
PQOnHeap random insert,2000,591
PQOnHeap random insert,4000,1182
PQOnHeap random insert,5000,731
PQOnHeap random insert,7500,501
PQOnHeap random insert,10000,521
PQOnHeap random insert,12500,842
PQOnHeap random insert,15000,921
PQOnHeap random insert,17500,861
PQOnHeap random insert,20000,972
PQOnBST random insert,500,9477
PQOnBST random insert,1000,21691
PQOnBST random insert,2000,48321
PQOnBST random insert,4000,92062
PQOnBST random insert,5000,118332
PQOnBST random insert,7500,199504
PQOnBST random insert,10000,286707
PQOnBST random insert,12500,320119
PQOnBST random insert,15000,407834
PQOnBST random insert,17500,480539
PQOnBST random insert,20000,535513
```
We can see that we rolled a pretty bad seed / sequence of numbers, seeing that 
the BST version shows a very linear graph, with a slope of 1, while the Heap version is somewhat constant (although it reaches a temporary point where
it has a linear increase in runtime), as the slope is 1 at this point.  This makes somewhat sense
because our random values are modded with the greatest input size, meaning we have a very high chance of rolling a low value
to start with and continously rolling values higher than it.  This is especially the case
as the method of generating random numbers was to create an initially sorted array of numbers
and swap random indices together, which even done 30 * n times likely resulted in a somewhat loosely sorted array.
This is also especially the case because the performance of a BST can be very different depending on the order at which elements are inserted, dictating how unbalanced an BST could be,  For example,
inserting elements that are relatively close together in a loose order can cause the 
next element that is vastly greater/smaller than all the previous elements can cause a requirement to traverse the entire BST.

### Workload of Mixed Insert/ExtractMin in a PriorityQueue
The time for 2 inserts and 2 contains calls alternatign when the priority queue has n elements was measured.
The priorityqueue initially has n random elements already inserted.
![PriorityQueue Mixed Insert/ExtractMin Time Complexity Graph](../public/pq_mixed.png)
```
title,items,median time(ns)
PQOnHeap mixed insert/extractMin,500,4799
PQOnHeap mixed insert/extractMin,1000,932
PQOnHeap mixed insert/extractMin,2000,791
PQOnHeap mixed insert/extractMin,4000,802
PQOnHeap mixed insert/extractMin,5000,822
PQOnHeap mixed insert/extractMin,7500,782
PQOnHeap mixed insert/extractMin,10000,2024
PQOnHeap mixed insert/extractMin,12500,1923
PQOnHeap mixed insert/extractMin,15000,881
PQOnHeap mixed insert/extractMin,17500,2275
PQOnHeap mixed insert/extractMin,20000,1763
PQOnBST mixed insert/extractMin,500,3416
PQOnBST mixed insert/extractMin,1000,3066
PQOnBST mixed insert/extractMin,2000,2685
PQOnBST mixed insert/extractMin,4000,2445
PQOnBST mixed insert/extractMin,5000,18805
PQOnBST mixed insert/extractMin,7500,19236
PQOnBST mixed insert/extractMin,10000,33633
PQOnBST mixed insert/extractMin,12500,32952
PQOnBST mixed insert/extractMin,15000,28724
PQOnBST mixed insert/extractMin,17500,26329
PQOnBST mixed insert/extractMin,20000,26790
```
We can see that for the BST, we are generally logarithmically increasing, as the slope is significantly less than 1 and positive.  However, 
One interesting quirk is that there is a large spike in runtime.  This could be caused by the fact that since we are timing the sum of all operations, one of the extractions for the BST
required a very deep traversal down the tree the entire tree to not only find the element to delete,
but to find the element to replace the element in the tree with.
For the Heap based priority queue, we see that we are roughly increasing logarithmically, as we see the slope of our runtime is significantly less than 1.
However, we see an interesting feature where we see a zigzag.  This can likely be explained by the fact that these occur at doubling sizes, 
meaning that we require a resize and copy of our original array.


### Overall Comparison Between Heap and BST based PQ
Overall, due to the fact that a BST requires constant reading and writing in random
places in memory, it is unable to make much use of a CPU/OS's caching, and has
to constally require creating a syscall, which is much slower as it requires handling 
computation to kernal space, compared to the heap's array which only requires a memory
access in a contiguous chunk in memory, which are also aligned as well.  The only
time where it experiences significant slowdows is when it experiences the need to expand the
array, in which it has to do a very slow O(n) copy over of the data in the array.

### Workload of Contains in a OrderedSet
The median time for searching the item n / 2
with n random items mod n was measured.  
![OrderedSet Contains-Heavy Time Complexity Graph](../public/orderedset_contains.png)
```
title,items,median time(ns)
OrderedSet Contains-heavy,250,1022
OrderedSet Contains-heavy,500,811
OrderedSet Contains-heavy,750,1553
OrderedSet Contains-heavy,1000,1684
OrderedSet Contains-heavy,1250,932
OrderedSet Contains-heavy,2500,1503
OrderedSet Contains-heavy,3750,1433
OrderedSet Contains-heavy,5000,1653
OrderedSet Contains-heavy,6250,1502
OrderedSet Contains-heavy,7500,1503
OrderedSet Contains-heavy,8750,1523
OrderedSet Contains-heavy,10000,2174
```
We can see that in the graph, the the rough slope for is roughly 1/3, meaning we have
a runtime of n^(1/3), which is roughly similar to log(n).  As such, we can see that the time to search
for a value was roughly log(n), which matches our prediction.  
This makes sense as we expect that when our BST is roughly linear, it
should perform searches with O(log n) time.  However, as n^1/3 grows still faster than log n asympottically, which is surprising.
This can likely be accounted for by the fact that the BST is likely not perfectly balanced, but still
has some inefficiancies in some branches.


### Workload of Sorted insert in a OrderedSet
We measured the median to for inserting the value n-1
into an orderedset with values 0 - n-1 (exclusive) already inserted in order)
![OrderedSet Sorted Insert Time Complexity Graph](../public/orderdset_sorted.png)
```
title,items,median time(ns)
OrderedSet Sorted Insert,250,6161
OrderedSet Sorted Insert,500,16421
OrderedSet Sorted Insert,750,18424
OrderedSet Sorted Insert,1000,27802
OrderedSet Sorted Insert,1250,31730
OrderedSet Sorted Insert,2500,52608
OrderedSet Sorted Insert,3750,91612
OrderedSet Sorted Insert,5000,124833
OrderedSet Sorted Insert,6250,200706
OrderedSet Sorted Insert,7500,187301
OrderedSet Sorted Insert,8750,237014
OrderedSet Sorted Insert,10000,286406
```
As we can see in the graph, we see a stright diagonal line in line with a slope of 1.  This
does not match our prediction for our time complexity, which was O(log n).  However,
this makes perfect sense as our time complexity is dependent on the BST being balanced,
in this case it is very much not.  As such, it requires a O(n) operation to traverse the entire
right side of our BST (which is essentially a linked list) to find our location of insert.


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

In addition, all benchmarks should be taken with a grain of salt as computer hardware, cpu architecture, compiler optimizations,
memory mapping, cpu performance profile, and so many other factors may affect runtime.  In addition, timing was only done for the 
function itself, and as such can not account for differences caused by memory access for the random input benchmarks, differences in stack allocations for function calls, etc.
