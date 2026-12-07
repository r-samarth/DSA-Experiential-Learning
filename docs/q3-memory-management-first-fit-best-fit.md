# Q3 — Operating System Memory Management

## 1. Problem in simple words

The operating system has free memory blocks. When a process requests memory, the system must choose a free block that is large enough.

This sample compares:

- **First Fit:** choose the first free block that is large enough.
- **Best Fit:** choose the smallest free block that is large enough.

The starting free blocks are:

`100 KB → 250 KB → 400 KB → 150 KB → 300 KB`

The program performs the five operations given in the assignment.

## 2. Important assumption

When a process is released, the program joins all free memory segments that are next to each other in memory. This is called coalescing. It reduces external fragmentation.

A free segment is shown as FREE. An allocated segment is shown by its process ID.

## 3. First Fit — step-by-step result

| Operation | Resulting memory map |
|---|---|
| Initial | F100, F250, F400, F150, F300 |
| Allocate 200 KB to P1 | F100, P1-200, F50, F400, F150, F300 |
| Allocate 120 KB to P2 | F100, P1-200, F50, P2-120, F280, F150, F300 |
| Release P1 | F350, P2-120, F280, F150, F300 |
| Allocate 350 KB to P3 | P3-350, P2-120, F280, F150, F300 |
| Release P2 | P3-350, F850 |

Here F means a free segment. The First Fit rule chooses the first suitable free segment.

## 4. Best Fit — step-by-step result

| Operation | Resulting memory map |
|---|---|
| Initial | F100, F250, F400, F150, F300 |
| Allocate 200 KB to P1 | F100, P1-200, F50, F400, F150, F300 |
| Allocate 120 KB to P2 | F100, P1-200, F50, F400, P2-120, F30, F300 |
| Release P1 | F750, P2-120, F30, F300 |
| Allocate 350 KB to P3 | P3-350, F400, P2-120, F30, F300 |
| Release P2 | P3-350, F850 |

The release of P1 joins the neighbouring free segments. Best Fit then chooses the smallest suitable available segment.

## 5. What is external fragmentation?

External fragmentation happens when free memory is available but is split into smaller pieces.

For example, the total free memory may be 500 KB, but the largest free block may be only 300 KB. A process asking for 400 KB cannot fit into any one block.

The program shows:

- Total free space.
- Size of the largest free block.
- Difference between them as a simple external-fragmentation indicator.

## 6. Comparison and conclusion

| Point | First Fit | Best Fit |
|---|---|---|
| Selection | First suitable block | Smallest suitable block |
| Search | May stop early | Checks all free blocks |
| Speed | Often faster | May take longer |
| Fragmentation | Can leave unused pieces | Can leave very small unused pieces |

For this exact sequence, both strategies can allocate P3 after adjacent free blocks are joined. Both finish with P3 allocated and 850 KB free. Therefore, this example does not prove that one strategy always uses memory better.

## 7. Run the sample

~~~bash
make q3
./build/q3
~~~

The program runs the complete five-operation sequence first with First Fit and then with Best Fit. It prints the full memory map and free-space details after every operation.

## 8. What to explain in the video

Explain the selection rule for First Fit and Best Fit. Point out how a free block is split after allocation. Then show how releasing P1 joins adjacent free segments. Finally, explain why coalescing matters and why both methods succeed for P3 in this particular example.
