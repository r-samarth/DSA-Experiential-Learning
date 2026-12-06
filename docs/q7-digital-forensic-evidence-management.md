# Q7 — Digital Forensic Evidence Management System

## 1. Problem in simple words

A forensic laboratory receives digital evidence such as laptops, mobile phones and USB drives. It must record each item, track who is holding it, keep a history of transfers, allow the latest record change to be undone, and prepare reports for a case.

## 2. Data structures used

| Data structure | Use in the program | Why it is suitable |
|---|---|---|
| Singly linked list | Active evidence records | Records can be added and removed dynamically. |
| Singly linked list with head and tail | Chronological handling history | Events are appended at the end, so their order is preserved. |
| Stack using linked nodes | Undo information | The latest change is reversed first (LIFO). |

Each evidence record stores an evidence ID, case ID, description, investigator, current custodian and status.

## 3. How the program works

1. **Register:** Read the evidence details, check that the ID is not already present, save an undo entry and add a new node to the evidence list.
2. **Search:** Move through the linked list until the requested evidence ID is found.
3. **Update:** Save the old record on the undo stack, then change its description and status.
4. **Transfer:** Save the old record, change the custodian and set the status to IN CUSTODY.
5. **Delete:** Find the node, save its data on the undo stack, unlink it and free its memory.
6. **Undo:** Pop the latest undo entry. Depending on its action, remove a newly registered item, restore old values, or reinsert a deleted item.
7. **View history:** Traverse the history list from the first event to the last event.
8. **Case report:** Print active evidence records whose case ID matches the requested case.

## 4. Simple algorithms

~~~text
REGISTER(evidence)
    if evidence ID already exists
        display an error
    otherwise
        push evidence details onto undo stack
        create and insert a new evidence node
        append a REGISTER event to history

UNDO()
    if undo stack is empty
        display "Nothing to undo"
    otherwise
        oldEntry = pop undo stack
        reverse the action stored in oldEntry
        append an UNDO event to history
~~~

## 5. Demonstration

Run the program and choose **10 — Run demo**. The built-in demonstration creates three evidence records, records transfers, updates a record, undoes the latest update, records another update and transfer, searches for a record, and logs a report event. It then prints the handling history in chronological order.

Use the normal menu to manually test deletion, undo, searching, record listing and case-wise reports.

## 6. Time and space complexity

Let n be the number of active evidence records and h be the number of history events.

| Operation | Time | Explanation |
|---|---:|---|
| Add record after duplicate check | O(n) overall | Duplicate checking searches the list; insertion itself is O(1). |
| Search | O(n) | Every node may need to be checked. |
| Update / transfer | O(n) | Finding the record takes O(n); changing fields is O(1). |
| Delete | O(n) | The target node and previous node must be found. |
| Append history event | O(1) | A tail pointer is maintained. |
| Undo | O(n) worst case | The stack pop is O(1), but locating the affected record can take O(n). |
| Case report | O(n) | Every active record may need to be checked. |

Space is O(n + h + u), where u is the number of undo entries retained.

## 7. Limitations and important notes

- Data is stored in memory only. Closing the program clears the records.
- The history is an application log, not a tamper-proof forensic audit trail. A real forensic system would need protected storage, access controls, trusted timestamps and integrity checks.
- Undo does not erase the history. It adds an UNDO event, so the sequence remains visible.
- This is an academic demonstration and must not be used to manage real evidence.

## 8. What to explain in the video

Explain why linked lists suit changing evidence records, why the undo stack follows LIFO order, and why the history list is appended in chronological order. Run option 10 and show the printed history. Finally, use the menu to show a search or case report.
