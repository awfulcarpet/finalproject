# Final Project Proposal

### Members: Kyle (Solo)

### Track: Heap / BST

### Prediction Table

All values of n are the number of elements in the Priority Queue
| Implementation       | Operation/Method | Time Complexity | Justification |
| -------------------- | ---------------- | --------------- | ------------- |
| PQ using Heap        | peekMin          | O(1)            | The heap stores the start of the PQ, in which looking up the first element is as trivial as seeing what the pointer points to. |
| PQ using Heap        | insert           | O(log(n))       | Removing the root instantiate a bubbling down of the last element in the array of the heap, requiring log(n) comparisons/swaps to satisfy the heap invarient |
| PQ using Heap        | extractMin       | O(log(n))       | Inserting an element using a heap in the worst case being the item being bigger than all elements requires comparing against height of head number of elements as we bubble the item all the way up to the root |
| PQ using Heap        | size             | O(1)            | The heap already contains the size publically accesible (assuming this because include/ is not published) |
| PQ using Heap        | ~PriorityQueue   | O(1)            | The Heap deconstructor only needs to delete an array which only needs to call delete |
| OrderedSet using BST | insert           | O(log(n))       | inserting in a balanced BST requires log(n) comparisons to find the location of insertion |
| OrderedSet using BST | contains         | O(log(n))       | Searching in a balanced BST requires log(n) comparisons |
| OrderedSet using BST | remove           | O(log(n))       | For a balanced BST, we require at most log(n) operations (finding and reordering after deletion) |
| OrderedSet using BST | min              | O(log(n))       | For a balanced BST, we require at most log(n) operations to reach the left most leaf |
| OrderedSet using BST | min              | O(log(n))       | For a balanced BST, we require at most log(n) operations to reach the right most leaf |
| OrderedSet using BST | inOrder          | O(n)            | We must visit each node starting from that node to count / do an operation on each order; We are simply doing a in order traversal of the entire BST |
| OrderedSet using BST | size             | O(n) or O(1)    | A BST doesn't keep track of its size so we must traverse and count each node, unless we keep track of this for every insert/deletion we do | 
| OrderedSet using BST | ~OrderedSet      | O(n)            | We require freeing every pointer in the BST, meaning we have to visit every node |
