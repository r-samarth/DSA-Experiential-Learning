# Q5 — Music Playlist Management System

## 1. Problem in simple words

A music app needs to store songs in a playlist. Users should be able to add a song, remove a song, move to the next song and move to the previous song. The playlist may also repeat continuously.

The assignment compares three linked lists:

1. Singly linked list.
2. Doubly linked list.
3. Circular doubly linked list.

## 2. Main difference

| Linked list | Links in each node | Navigation |
|---|---|---|
| Singly | next | Forward only |
| Doubly | previous and next | Forward and backward |
| Circular doubly | previous and next, with last connected to first | Forward, backward and continuous |

A doubly linked list uses extra memory for the previous pointer. A circular doubly linked list has the same two pointers and also connects the ends.

## 3. Playlist operations

The starting playlist is:

`A → B → C → D → E`

The program performs:

1. Delete song C.
2. Insert song F after song B.

The final playlist is:

`A → B → F → D → E`

The program performs these operations separately on all three linked-list versions.

## 4. Previous and next songs

- In a **singly linked list**, moving to the next song is direct. To find the previous song, the program starts at the head and searches for the node before the current song.
- In a **doubly linked list**, the previous and next pointers allow direct movement in both directions.
- In a **circular doubly linked list**, the previous and next pointers work in both directions, and the last song links back to the first.

The circular version plays two rounds to demonstrate continuous traversal.

## 5. Time and space complexity

Let n be the number of songs.

| Operation | Singly linked list | Doubly linked list | Circular doubly linked list |
|---|---:|---:|---:|
| Search for a song | O(n) | O(n) | O(n) |
| Insert after a known node | O(1) | O(1) | O(1) |
| Delete after finding node | O(n) to find previous | O(1) with node pointer | O(1) with node pointer |
| Move to next | O(1) | O(1) | O(1) |
| Move to previous | O(n) by scanning | O(1) | O(1) |
| Space per node | One link | Two links | Two links |

## 6. Recommendation

The circular doubly linked list is the most suitable of these three for a playlist that needs previous, next and continuous repetition. It can move from E back to A without reaching a NULL pointer.

## 7. Run the sample

~~~bash
make q5
./build/q5
~~~

The program shows all three lists before and after deleting C and inserting F after B. It then shows previous and next navigation and plays two rounds of the circular playlist.

## 8. What to explain in the video

Show the three types of linked lists and explain the links in each node. Demonstrate the final playlist A, B, F, D, E. Point out that a singly linked list needs a search to move backward, while a doubly linked list can move backward directly. Finish by showing E connecting back to A in the circular list.
