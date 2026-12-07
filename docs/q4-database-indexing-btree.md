# Q4 — Database Indexing for Large-Scale Applications

## 1. Problem in simple words

An online shopping website may contain millions of product records. It needs a way to find records, add new records, remove records and retrieve a range of records efficiently.

The assignment compares:

- Binary Search Tree (BST)
- B-Tree
- B+ Tree

## 2. Short comparison

| Structure | Main idea | Useful point |
|---|---|---|
| BST | Smaller keys go left; larger keys go right | Simple, but can become unbalanced |
| B-Tree | A node can contain multiple keys and children | Keeps the tree balanced and reduces its height |
| B+ Tree | Data entries are stored in leaf nodes; leaves are linked | Very good for range-based searches |

## 3. B-Tree order 4

For this assignment, order 4 means:

- Maximum 4 children per node.
- Maximum 3 keys per node.
- A full node must split before another key is inserted into it.

The program uses the minimum-degree notation t = 2, which represents this order-4 B-Tree.

## 4. Insertion

The program inserts:

`10, 20, 30, 40, 50, 60, 70, 80, 90, 100`

When a node is full, the program splits it. The middle key moves up to the parent, and the remaining keys are divided between two nodes.

The program prints the tree after every insertion, so the split can be seen in the terminal.

## 5. Deletion

The program then deletes keys 40 and 60.

When a key is deleted from an internal node, the program replaces it with a predecessor or successor when possible. If a child has too few keys, the program borrows a key from a sibling or merges nodes.

The tree remains balanced after deletion.

## 6. B+ Tree range search

Suppose a store wants all product prices from ₹500 to ₹900.

A B+ Tree first searches for the first matching price in a leaf. It then follows the links between leaf nodes to read the next prices in order. This makes range retrieval efficient.

**Scope of this sample:** The C program implements B-Tree insertion, search, splitting, traversal and deletion. BST and B+ Tree are explained in this guide; the sample does not implement a full B+ Tree.

## 7. Run the sample

~~~bash
make q4
./build/q4
~~~

The program displays the B-Tree after each insertion, searches for 70, deletes 40, deletes 60 and prints the final sorted traversal.

## 8. Complexity

For a balanced B-Tree, search, insertion and deletion take O(log n) time, where n is the number of keys. Each node can hold several keys, which reduces the number of levels visited.

A plain BST can take O(n) time in the worst case if it becomes a chain. A balanced BST takes O(log n) time.

## 9. Recommendation

A B+ Tree is a strong choice for large database indexes because it keeps the data entries in linked leaf nodes and supports range retrieval. The B-Tree program in this repository demonstrates the key balancing idea through splitting and merging.

## 10. What to explain in the video

Explain what order 4 means. Show the insertion sequence and point to the middle key when a split occurs. Then demonstrate deletion of 40 and 60. Finish with the B+ Tree leaf-link idea and why it helps retrieve a range of product prices.
