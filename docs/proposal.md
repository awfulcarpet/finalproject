# Final Project Proposal

### Members: Kyle (Solo)

### Track: Heap / BST

### Prediction Table

All values of n are the number of elements in the Priority Queue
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
