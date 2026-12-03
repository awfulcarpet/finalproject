# Presentation

## Track
Track: BST/Heap for PQ as well as an OrderedSet on a BST

## Interesting Plot 
![PQ Sorted Comparison](../public/pq_sorted.png)
Interesting thing is the spike at the the lowest n data point and large fluctuations
in the loglog plot of the sorted data.  The likely explanation is that the initial 
insert for the lowest value of n caused a doubling of the internal heap array, causing a O(n)
operation to copy over to a new array.  In addition, it could be due to the lack of a cache for the function
internal to the memory.
The other small spikes are the result of a requirement to call doubleArray, requiring a O(n) operation to create and copy over a new array;

## Interesting Bug
One interting bug was that in the initial implementation of heap::insert, the array used
to hold previous values was never freed and caused memory leaks.  In addition, the
size of such array was slightly lower than required, causing undefined behavior and
memory-out-of-bound errors.  This was fixed by simply adding a ```delete[] prev``` and 
multiplying the allocation by a small amount
