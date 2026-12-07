# Q6 — Frequently Accessed Record Retrieval

## 1. Problem in simple words

An organisation stores employee records in a search tree. Some records are searched more often than others. The question compares an ordinary Binary Search Tree (BST) with a Splay Tree.

The program inserts the same keys into both trees:

`100, 50, 150, 25, 75, 125, 175`

It then searches for:

`25, 75, 125`

## 2. Ordinary BST

In a BST:

- A smaller key is placed on the left.
- A larger key is placed on the right.
- Searching follows left or right links until the key is found.

An ordinary BST does not change its shape after a search.

## 3. Splay Tree

A Splay Tree is a BST that moves the searched key to the root using rotations. The next search for that key can then be very quick.

The main rotation patterns are:

- **Zig:** one rotation when the accessed node is a child of the root.
- **Zig-Zig:** two rotations in the same direction.
- **Zig-Zag:** two rotations in opposite directions.

The sample uses recursive splaying. It counts rotations and prints the tree after each requested search.

## 4. Search demonstration

The program searches for 25, 75 and 125 in this order.

- The ordinary BST reports whether the key exists. Its tree remains unchanged.
- The Splay Tree searches for the key, performs the required rotations and moves the found key to the root.
- The program prints the new Splay Tree after each search and shows its current height.

## 5. Height and search performance

Height is the number of levels on the longest path from the root to a leaf.

| Structure | Search behaviour |
|---|---|
| Ordinary BST | Average search can be O(log n) when its shape is good; worst case is O(n) if it becomes unbalanced. |
| Splay Tree | One search can take O(n) in the worst case, but a sequence of operations has O(log n) amortized cost per operation. Frequently used keys tend to move near the root. |

A Splay Tree does not promise that every individual search is O(log n). Its benefit is seen over a sequence of searches.

## 6. Run the sample

~~~bash
make q6
./build/q6
~~~

The program displays both trees after insertion. It then searches for 25, 75 and 125, showing the Splay Tree after every search and printing the number of rotations.

## 7. Recommendation

A Splay Tree can be useful when the same records are accessed repeatedly because recently accessed keys move near the root. An ordinary BST is simpler, but it does not adjust itself after a search.

## 8. What to explain in the video

First, show how the same keys are inserted in both trees. Explain that the ordinary BST stays unchanged after a search. Then search for 25, 75 and 125 in the Splay Tree. Point to the rotations and show how the searched key moves to the root.
