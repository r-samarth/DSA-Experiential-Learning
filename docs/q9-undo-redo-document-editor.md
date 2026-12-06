# Q9 — Intelligent Undo–Redo Document Editor

## 1. Problem in simple words

A text editor must remember earlier document contents. Undo returns to the previous version, and redo restores a version that was undone. If a user makes a new edit after undoing, the old redo history must be cleared because it no longer matches the new editing path.

## 2. Data structures used

The program uses two stacks for every editing session:

- **Undo stack:** stores document contents from before changes.
- **Redo stack:** stores document contents that were replaced by an undo.

The active document is stored in a character array. A session array keeps a separate document and separate stacks for each session.

## 3. How the program works

1. **Insert text:** Check the position and document capacity. Push the current document onto the undo stack, clear the redo stack, move the remaining characters and copy the new text into the gap.
2. **Delete text:** Check the delete range, push the current document onto the undo stack, clear redo and shift the remaining characters to the left.
3. **Undo:** Push the current document onto the redo stack, then pop the latest snapshot from the undo stack and restore it.
4. **Redo:** Push the current document onto the undo stack, then pop and restore the latest redo snapshot.
5. **New edit after undo:** The redo stack is cleared before the new change is made.
6. **Multiple sessions:** Each session has its own document and its own two stacks. The user can switch between sessions.

## 4. Simple algorithms

~~~text
MAKE_CHANGE(newDocument)
    push current document onto undo stack
    clear redo stack
    update current document

UNDO()
    if undo stack is empty
        display "Nothing to undo"
    otherwise
        push current document onto redo stack
        current document = pop undo stack

REDO()
    if redo stack is empty
        display "Nothing to redo"
    otherwise
        push current document onto undo stack
        current document = pop redo stack
~~~

## 5. Demonstration

Run the program and choose **8 — Run 15+ operation demo**. The demo inserts and deletes text, performs undo and redo, makes a new edit after an undo (which clears redo), creates a second session, edits it and switches back to the first session. The document and both stack contents are printed during the demonstration.

## 6. Time and space complexity

Let L be the current document length and S be the number of snapshots stored in a stack.

| Operation | Time | Explanation |
|---|---:|---|
| Insert text | O(L) | Existing characters may need to move and a snapshot is copied. |
| Delete text | O(L) | Remaining characters are shifted and a snapshot is copied. |
| Push / pop one snapshot | O(L) | A complete document string is copied. |
| Undo / redo | O(L) | A snapshot is copied back into the current document. |
| Clear redo stack | O(1) | The redo top index is reset. |
| Switch session | O(1) | The active session index changes. |

Space is O(M × S × Lmax), where M is the number of sessions, S is the snapshots per stack and Lmax is the maximum document size.

## 7. Limitations and important notes

- The program supports up to 3 sessions, 300 bytes per document buffer and 30 snapshots per stack.
- Each stack entry stores a complete document snapshot. This is easy to explain, but uses more memory than storing only the edit operation.
- Character positions are byte positions in a C string. Multi-byte Unicode characters are not treated as one visual character.
- A full editor would need file saving, dynamic memory and a more advanced history format.

## 8. What to explain in the video

Show the document and both stacks after an insert, delete, undo and redo. Highlight the important rule: making a new edit clears the redo stack. Finish by showing that Session A and Session B maintain separate histories.
