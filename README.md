# Data Structures and Applications — Experiential Learning

Beginner-friendly C implementations and explanations for Questions 7–10 of the **Data Structures and Application (1BCS304)** assignment.

The assignment asks for four small applications. Each application is implemented as a menu-driven terminal program in C. A separate Markdown guide explains the problem, data structures, program flow, sample demonstration, limitations, and complexity in simple language.

## Programs

| Question | Application | Main data structures | C source | Explanation |
|---|---|---|---|---|
| Q7 | Digital Forensic Evidence Management | Singly linked lists and a stack | [Source](src/q7_digital_forensic_evidence_management.c) | [Guide](docs/q7-digital-forensic-evidence-management.md) |
| Q8 | Smart City Traffic Management | Four circular queues and an emergency priority queue | [Source](src/q8_smart_city_traffic_management.c) | [Guide](docs/q8-smart-city-traffic-management.md) |
| Q9 | Undo–Redo Document Editor | Two stacks per editing session | [Source](src/q9_undo_redo_document_editor.c) | [Guide](docs/q9-undo-redo-document-editor.md) |
| Q10 | Hospital Bed and Ambulance Allocation | Patient/resource arrays and priority-based selection | [Source](src/q10_hospital_resource_allocation.c) | [Guide](docs/q10-hospital-resource-allocation.md) |

> Questions 1–6 are analysis and worked-example questions in the assignment document. This repository contains the C applications explicitly required for Q7–Q10.

## Requirements

- GCC or Clang with C11 support
- Terminal or command prompt
- make is optional; each file can also be compiled directly

Check the compiler:

~~~bash
gcc --version
~~~

## Compile and run

Compile one program at a time from the repository root:

~~~bash
make q7
./build/q7

make q8
./build/q8

make q9
./build/q9

make q10
./build/q10
~~~

Or compile directly:

~~~bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/q7_digital_forensic_evidence_management.c -o q7
./q7
~~~

Replace the Q7 filename with the required source file for another question.

## Demonstration mode

Each program includes a built-in demonstration that runs a prepared sequence of operations. Use it to understand the flow and capture a terminal demonstration. The exact menu option is listed in the matching question guide. You can also run all four demonstrations with `make demos`.

## Repository layout

~~~text
.
├── .github/workflows/compile.yml
├── docs/                 # One explanation file per application
├── examples/             # Demonstration output and notes
├── src/                  # Four independent C programs
├── Makefile
└── README.md
~~~

## Important implementation notes

These are small academic demonstrations, not production hospital, traffic-control, or forensic systems. They use in-memory data and reset when the program exits. They do not connect to real databases, sensors, traffic lights, medical equipment, or forensic storage.

Read the matching guide before presenting each program. The guides state the assumptions and simplified behavior that should be mentioned during a demonstration.

## Build all programs

~~~bash
make all
~~~

Run the compiler checks without producing a release:

~~~bash
make clean
make all
~~~

## Learning outcomes

By studying these programs, a student can practise linked-list operations, stack-based undo, circular queues, priority handling, searching, record management, resource allocation, and basic time/space complexity analysis.
