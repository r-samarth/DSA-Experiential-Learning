# Data Structures and Applications — Experiential Learning

Beginner-friendly C sample programs and simple Markdown explanations for all ten questions in the **Data Structures and Application (1BCS304)** experiential-learning assignment.

Questions 1–6 are small demonstration programs for the comparison and worked-example problems. Questions 7–10 are menu-driven application programs.

## All ten questions

| Question | Application / topic | Main data structures | C source | Explanation |
|---|---|---|---|---|
| Q1 | Intelligent Browser History Management | Two stacks and doubly linked list | [Source](src/q1_browser_history_management.c) | [Guide](docs/q1-browser-history-management.md) |
| Q2 | Emergency Response and Patient Scheduling | FIFO queue and priority queue | [Source](src/q2_emergency_patient_scheduling.c) | [Guide](docs/q2-emergency-patient-scheduling.md) |
| Q3 | OS Memory Management | Linked list of memory segments; First Fit and Best Fit | [Source](src/q3_memory_management_first_fit_best_fit.c) | [Guide](docs/q3-memory-management-first-fit-best-fit.md) |
| Q4 | Database Indexing | Order-4 B-Tree | [Source](src/q4_database_indexing_btree.c) | [Guide](docs/q4-database-indexing-btree.md) |
| Q5 | Music Playlist Management | Singly, doubly and circular doubly linked lists | [Source](src/q5_music_playlist_management.c) | [Guide](docs/q5-music-playlist-management.md) |
| Q6 | Frequently Accessed Record Retrieval | BST and Splay Tree | [Source](src/q6_frequently_accessed_records_splay_tree.c) | [Guide](docs/q6-frequently-accessed-records-splay-tree.md) |
| Q7 | Digital Forensic Evidence Management | Linked lists and undo stack | [Source](src/q7_digital_forensic_evidence_management.c) | [Guide](docs/q7-digital-forensic-evidence-management.md) |
| Q8 | Smart City Traffic Management | Circular queues and emergency priority queue | [Source](src/q8_smart_city_traffic_management.c) | [Guide](docs/q8-smart-city-traffic-management.md) |
| Q9 | Undo–Redo Document Editor | Two stacks per editing session | [Source](src/q9_undo_redo_document_editor.c) | [Guide](docs/q9-undo-redo-document-editor.md) |
| Q10 | Hospital Bed and Ambulance Allocation | Patient and resource arrays with priority-based selection | [Source](src/q10_hospital_resource_allocation.c) | [Guide](docs/q10-hospital-resource-allocation.md) |

## Requirements

- GCC or Clang with C11 support
- Terminal or command prompt
- `make` is optional; individual files can also be compiled directly

Check your compiler:

~~~bash
gcc --version
~~~

## Compile all ten programs

From the repository root:

~~~bash
make all
~~~

This creates executable files in the `build/` directory.

## Run one program

Use any of these commands:

~~~bash
make q1
make q2
make q3
make q4
make q5
make q6
make q7
make q8
make q9
make q10
~~~

Or run a compiled executable directly, for example:

~~~bash
./build/q4
~~~

## Run the demonstrations

~~~bash
make demos
~~~

Q1–Q6 automatically run their fixed sample sequence. Q7–Q10 use their built-in demonstration menu options.

For a question-by-question explanation of what the program does, the sample inputs, assumptions, complexity and what to show in a presentation, open the matching Markdown file in `docs/`.

## Important learning notes

- **Q1:** The browser sample starts from HOME and performs the exact A, B, C, Back, Back, Forward, D, Back sequence.
- **Q2:** Priority 1 is the most urgent. Equal-priority patients keep their arrival order.
- **Q3:** The memory simulation joins adjacent free segments after a process is released. This coalescing assumption is described in its guide.
- **Q4:** The C sample implements an order-4 B-Tree, including splitting, search, traversal and deletion. The BST and B+ Tree are compared in the guide; a full B+ Tree implementation is not included.
- **Q5:** The sample performs the playlist changes using all three linked-list types.
- **Q6:** The sample prints both trees and shows the Splay Tree after each requested search.
- **Q7–Q10:** These are academic terminal demonstrations with in-memory sample data. They are not production forensic, traffic-control or hospital systems.

## Repository layout

~~~text
.
├── .github/workflows/compile.yml
├── docs/                 # Ten question-by-question Markdown guides
├── examples/             # Demo notes
├── src/                  # Ten C programs
├── Makefile
└── README.md
~~~

## Learning outcomes

These examples practise stacks, queues, priority queues, linked lists, tree operations, memory allocation, searching, record management, undo/redo, resource allocation, and time/space complexity analysis.
