# Q2 — Emergency Response and Patient Scheduling

## 1. Problem in simple words

A hospital receives patients with different emergency levels. A normal FIFO queue serves the patient who arrived first. A priority queue serves the most urgent patient first.

In this sample, priority 1 means the most urgent and priority 5 means the least urgent.

## 2. Data structures used

### Simple FIFO queue

FIFO means First In, First Out. The first patient who joins the queue is the first patient served.

### Priority queue

Each patient has an ID and a priority number. The program keeps the patients in priority order. When two patients have the same priority, their arrival order is kept.

This example uses a sorted array to keep the priority queue simple.

## 3. Sample patients

| Arrival order | Patient | Priority |
|---:|---|---:|
| 1 | P1 | 3 |
| 2 | P2 | 1 |
| 3 | P3 | 5 |
| 4 | P4 | 2 |
| 5 | P5 | 1 |

The FIFO service order is:

`P1 → P2 → P3 → P4 → P5`

The priority service order is:

`P2 → P5 → P4 → P1 → P3`

P2 and P5 have the same priority, so P2 stays before P5 because P2 arrived first.

## 4. Comparison

| Point | FIFO queue | Priority queue |
|---|---|---|
| Fairness | Fair by arrival time | Fair by emergency priority |
| Waiting time | A critical patient may wait behind earlier patients | Critical patients can be served sooner |
| Emergency response | Does not consider medical urgency | Gives urgent cases preference |
| Main risk | Delay for critical cases | Low-priority patients may starve |

## 5. Starvation and its solution

Starvation means a low-priority patient keeps waiting because more urgent patients continue to arrive.

One possible solution is **priority aging**. The waiting time can slowly improve a patient's priority, so a patient who has waited for a long time eventually gets served.

In an actual hospital, trained medical staff must set the urgency level using a proper triage process. A small classroom program cannot make medical decisions.

## 6. Run the sample

~~~bash
make q2
./build/q2
~~~

The program inserts all five patients into both queues, prints the queue after every arrival, and then prints the service order for FIFO and priority scheduling.

## 7. Time and space complexity

Let n be the number of patients.

| Operation | FIFO queue | Sorted-array priority queue |
|---|---:|---:|
| Insert | O(1) | O(n) because entries may shift |
| Remove next | O(1) | O(n) because entries shift left |
| Display | O(n) | O(n) |
| Space | O(n) | O(n) |

## 8. Recommendation

For a hospital emergency department, priority-based scheduling is more suitable because critical patients need faster attention. A fair system should also monitor waiting time and use a rule such as priority aging to reduce starvation.

## 9. What to explain in the video

Show the five patients and their priority numbers. Explain why FIFO gives P1 the first turn, while the priority queue gives P2 the first turn. Point out that P2 and P5 keep their arrival order because their priorities are equal. Finish by explaining starvation and priority aging.
