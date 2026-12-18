# Student lab guide

## How generic storage works

Choose one element type per container. Pass its size to the constructor, then pass the address of a value on insertion. The library copies that many bytes. A successful read copies the same number of bytes to your output buffer. Use a correctly sized, writable object. C cannot check the type behind a void pointer.

For example, a record containing an integer and a fixed char array is copied in full. A record containing a char pointer copies only the address. Keep its target alive and release it yourself. Containers release their own buffers, nodes and metadata. They do not free pointers inside your records. Never pass a short string literal as a larger fixed-size record.

- Constructors return NULL for invalid parameters or allocation failure. Destroy each successful allocation once.
- Positions start at zero. Use DS_OK for success, DS_EMPTY for underflow, DS_RANGE for invalid positions, DS_INVALID for bad arguments and DS_NOMEM for allocation failure.
- DS_MISSING means no matching element. A tree returns DS_DUPLICATE on an equal key. The hash table replaces the value for an equal key.
- List pops and removals, array pops and removals, stack pops and dequeues accept NULL to discard the output. Reads require a destination.
- A comparator returns a negative number, zero or a positive number. Use relational comparisons to avoid subtraction overflow. Use the same ordering throughout a tree's lifetime. Equal hash keys must give the same hash.
- Callback values are borrowed for the duration of the call. Never modify or free the container from inside a callback. Traversals can stop early on allocation failure. Check their return status.
- Use a single thread or synchronize externally. Avoid very deep unbalanced trees because recursive updates, validation and cleanup consume call stack space.

## Costs and invariants

Assume fixed-width records and constant-time callbacks. Here n is the element count, h the tree height and b the bucket count.

| Container | Condition to preserve | Time |
|---|---|---|
| Singly linked list | Last node points to NULL | Push at either end and pop front O(1), pop back and search O(n) |
| Doubly linked list | Each forward link has a matching backward link | Push and pop at either end O(1), search O(n) |
| Circular list | Tail points to head whenever nonempty | Rotate O(1), pop back O(n) |
| Dynamic array | Logical index zero starts at the front offset | Get, set and shift O(1), push amortized O(1), middle edits O(n) |
| Stack and queue | Only the designated end can be removed | List O(1), array insertion amortized O(1) |
| Chained hash table | Each key belongs to one bucket | Expected O(1 + n/b) with uniform hashing, worst O(n) |
| BST | Left keys are smaller and right keys larger | Search and updates O(h), worst O(n) |
| AVL | Child heights differ by at most one | Search and updates O(log n) |

List nodes and trees use O(n) total storage. Arrays keep their peak capacity until destroyed. The hash table uses O(n + b). Both tree traversals take O(n) time. In-order traversal stores a path of O(h) nodes. Level-order traversal uses space proportional to the widest level.

## Experiments

1. **Singly linked list.** Trace the removal of the only node. Which two fields must become NULL? Change the record type to a book with an ID and an inline title. Add a match callback that finds the ID.
2. **Doubly linked list.** Append 1, 2 and 3, then delete 2. Check both traversal directions. A broken backward link can be invisible during forward traversal.
3. **Circular list.** Rotate a three-node list four times. The new head should be the second original node. Explain why traversal stops after the stored count.
4. **Dynamic array.** Fill four slots, shift twice and append three values. Draw the physical slots before growth. Verify that the resulting logical values are 3, 4, 5, 6 and 7 when starting at 1.
5. **Stack.** Push A through D using both backends. Verify D C B A and check that peek leaves the size unchanged.
6. **Queue.** Repeat that experiment with enqueue and dequeue. Verify A B C D. Locate the line that moves the array's starting offset.
7. **Hash table.** Use one bucket, insert two IDs, update the first and delete the second. Confirm that an update never increases the count. What happens to search time as the chain grows?
8. **BST.** Insert 4, 2, 6, 1, 3, 5 and 7. Delete 4. Explain why 5 can take its place. Compare the stack-based in-order traversal with the queue-based level order.
9. **AVL.** Try 3-2-1, 1-2-3, 3-1-2 and 1-3-2. Each should promote 2. Identify which two cases require two rotations. Run the BST and AVL demos with sorted input and compare their heights.
10. **Scheduler.** Follow ID 14 through the queue, completion tree and undo stack. Add a third station and a fourth student, updating the expected checks. Keep the hash table as the only registry of student records.

## Debugging a pointer update

Run `make clean && make CFLAGS="-O0 -g" slist`. With GDB installed, start `gdb build/test-slist`, use `break unlink_node`, then `run`. Inspect `*list`, `*node` and `prev` before stepping through the update. Stop inspecting a node once it has been freed.

## Advanced labs

11. [Binary heap](../modules/11_heap/README.md) stores one complete binary tree in an array. A node at i has children at 2i + 1 and 2i + 2 if those indices are in range.
12. [Disjoint sets](../modules/12_dsu/README.md) track connected components. A repeated union returns DS_DUPLICATE. Check that the component count falls only after successful merges.
13. [Red-black trees](../modules/13_rbtree/README.md) use left-leaning links. Compare the equal black-height condition with the AVL height condition.
14. [B-trees](../modules/14_btree/README.md) keep multiple sorted keys per node. Trace the promoted key after a split and the separator used during a merge.
15. [Fibonacci heaps](../modules/15_fib/README.md) defer linking until extraction. A handle is borrowed, belongs to a single current heap and becomes invalid after its item is removed. Meld requires identical widths and comparator function pointers.
16. [Graphs](../modules/16_graph/README.md) use zero-based vertex indices and weighted edges. The traversal callback receives a pointer to a size_t. The Kruskal callback receives a pointer to an Edge. Copy records you want to retain before returning. Traversal uses the edges without their weights. On the example graph Kruskal takes weights 1, 2 and 3 and skips the heavier edge.

The new ordered sets use rb_ and bt_ prefixes. Both reject duplicates. The heaps accept duplicates. Each package README explains its own performance guarantees.

## Further projects

Use the [coverage map](coverage.md) to select projects 17–30. Each folder includes its own example output and exercise. Compare projects 18 and 19 carefully. An overlap query on a set of intervals and a rectangle query on a set of points return different kinds of results.
