# Q1 — Intelligent Browser History Management System

## 1. Problem in simple words

A browser should let a user go to the previous page, move forward again, and remove old forward pages when a new page is visited. The assignment asks us to compare two ways to store this history:

1. Two stacks.
2. A doubly linked list.

The sample program demonstrates the same sequence with both methods:

`Visit A → Visit B → Visit C → Back → Back → Forward → Visit D → Back`

The program starts from a page named HOME.

## 2. Method 1 — Two stacks

- **Back stack:** keeps pages visited before the current page.
- **Forward stack:** keeps pages that can be opened again after pressing Back.
- **Current page:** stores the page currently shown.

### Main operations

- **Visit a new page:** push the current page onto the back stack, make the new page current, and clear the forward stack.
- **Back:** push the current page onto the forward stack and pop the latest page from the back stack.
- **Forward:** push the current page onto the back stack and pop the latest page from the forward stack.

The last page pushed is the first page removed. This is called LIFO: Last In, First Out.

## 3. Method 2 — Doubly linked list

Each page is a node with two links:

- `previous` points to the page before it.
- `next` points to the page after it.

The browser keeps a pointer to the current page.

- **Back:** move to `current->previous`.
- **Forward:** move to `current->next`.
- **Visit a new page:** delete all nodes after the current page, then add the new page after it.

This is how the old forward history is removed.

## 4. Expected sequence

| Operation | Current page | Back history | Forward history |
|---|---|---|---|
| Visit A | A | HOME | — |
| Visit B | B | HOME, A | — |
| Visit C | C | HOME, A, B | — |
| Back | B | HOME, A | C |
| Back | A | HOME | B, C |
| Forward | B | HOME, A | C |
| Visit D | D | HOME, A, B | — |
| Back | B | HOME, A | D |

After visiting D, page C is no longer in forward history. The final current page is B.

## 5. Comparison

| Operation | Two stacks | Doubly linked list |
|---|---|---|
| Visit a new page | O(1) | O(1), apart from removing forward nodes |
| Back | O(1) | O(1) |
| Forward | O(1) | O(1) |
| Remove forward history | Clear forward stack in O(1) | Delete nodes after current; O(k) for k old forward pages |
| Memory | Stores page names in two stacks | Stores each page and two links |

## 6. Which method is suitable?

Both methods support Back, Forward and clearing the forward history. Two stacks are simple and use less link-related memory. A doubly linked list is useful when the application needs to move directly between connected history nodes or keep richer page objects.

For a simple browser history, **two stacks are a clear and suitable choice**. A real browser may use a more advanced history model.

## 7. Run the sample

~~~bash
make q1
./build/q1
~~~

The program automatically performs the required sequence using both approaches and prints the stack or list contents after each operation.

## 8. What to explain in the video

Explain what the Back and Forward stacks store. Show how pressing Back moves the current page to the Forward stack. Then point out that visiting D clears page C from forward history. For the linked list, show how the current pointer moves left and right, and how nodes after the current page are removed when D is visited.
