# Design
## Heap
### Invariant
The invarient of a minheap is that each node/item has both children of the node being
greater than the node.
### Operation Cost Table
n = number of elements in heap
| Method | Time Complexity | Justification |
| ------ | --------------- | ------------- |
| peek   | O(1)            | Min heap stores elements as an array, the minimum element is the very first element array access is constant time |
| insert | O(log n) / O(n) | In the case requiring an expansion of the array, we need to run a O(n) operation to copy the elements to a new array.  Otherwise, we only need to do log(n) comparisons/swaps as we traverse up the heap "tree" as almost each node has 2 elements, as well as an additional log(n) comparisons/swaps in the case a duplicate element is added and the heap needs to be corrected|
| contains | O(n)          | we must do a linear search as the array of the heap is only loosely sorted (which is not enough to run a binary search) and can't have a better search algorithm run on it |
| pop    | O(log n)        | When removing, we must run minHeapify that runs a comparison on log n elements as we traverse down the heap tree |
| get_size| O(1)           | getter method so it is already computed |

## BST
### Invariant
The invarient is that every node is greater than every node on the left side, and smaller than (not equal in this case as no duplicates) every node on the right side.
### Operation Cost Table
n = number of elements in heap
| Method | Time Complexity | Justification |
| ------ | --------------- | ------------- |
| insert   | O(log(n))     | As the BST is "sorted" it only takes log(n) comparisons (when balanced) to find a position to insert an element |
| remove   | O(log n) | When the BST is balanced, it only takes log(n) comparisons to find node to delete, and at most another log(n) comparisons to find the node used to swap with when repairing the binary tree |
| getNode | O(log n) | when the BST is balanced, the tree only requires log(n) operations to find a node |
| size | O(1)           | getter method so it is already computed and is constant |
| inOrder| O(n) | requires a in-order traversal of all nodes |
| getHead | O(1)           | getter method so it is already computed and is constant|

## Priority Queue Using Heap
### Invariant
The invarient is that the items in the queue are in decreasing order of priority (in otherwords, the values of smallest to greatest).  Every element is popped in decreasing priority (increasing values)
### Operation Cost Table
n = number of elements in priority queue
| Method | Time Complexity | Mapping |
| ------ | --------------- | ------- |
| peekMin | O(1)           | we simply need to call heap.peek which is O(1) as the minimum value is at the start of the array in which access in constant time |
| insert | O(log n) / O(n) | we simply call heap.insert which is a O(log n) operation unless we have to create and copy over the internal array when expanding it in which it is O(n).|
| extractMin | O(log n)   | we simply call heap.pop which is O(log n) |
| size | O(1)  | we simply call heap.get_size which is a O(1) operation as it is stored internally |

## Priority Queue Using BST
### Invariant
The invarient is that the items in the queue are in decreasing order of priority (in otherwords, the values of smallest to greatest).  Every element is popped in decreasing priority (increasing values)
### Operation Cost Table
n = number of elements in priority queue
| Method | Time Complexity | Mapping |
| ------ | --------------- | ------- |
| peekMin | O(log n)           | we call bst.getHead and traverse to the left most leaf|
| insert | O(log n) | we simply call bst.insert and throw away any errors|
| extractMin | O(log n)   | we call the peekMin method and call bst.remove on that value|
| size | O(1)  | we simply call bst.size|

## Ordered Set Using BST
### Invarient
Every element is unique and is sorted (lowest to greatest in terms of BST leaf position, in which leftmost leaf is the lowest, rightmost leaf is highest)
### Operation Cost Table
n = number of elements in set
| Method | Time Complexity | Mapping |
| ------ | --------------- | ------- |
| insert | O(log n) | we simply do a O(log n) call to bst.insert|
| contains | O(log n) | we simply do a O(log n) call to bst.getNode to find a node in a BST |
| remove | O(log n) | we simply call a O(log n) bst.remove to do a removal of a node regardless of the number of children it has |
| min | O(log n) | we simply do a O(log n) tree traversal down to the left most leaf using the BST getHead method to get the root of the tree to traverse from|
| max | O(log n) | same process as min, but going down to the right most leaf|
| inOrder | O(n) | does an entirely inOrder traversal of the entire tree.  We simply call BST.inOrder, which is a O(n) operation as it traverses through every node |

