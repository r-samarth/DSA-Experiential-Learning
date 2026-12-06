# Q8 — Smart City Traffic Management System

## 1. Problem in simple words

A four-way junction receives vehicles from North, East, South and West. Normal vehicles wait in the queue for their direction. Emergency vehicles should be processed before normal traffic. The program also calculates waiting time, identifies congestion and suggests a green-light duration.

## 2. Data structures used

| Data structure | Use in the program | Why it is suitable |
|---|---|---|
| Four circular queues | Normal vehicles from each direction | Vehicles arrive at the rear and leave from the front. Circular indexing reuses array positions. |
| Sorted array priority queue | Emergency vehicles | The most urgent emergency vehicle is kept at the front. |

Priority 1 is the highest emergency priority. If two emergency vehicles have the same priority, the one that arrived earlier stays first.

## 3. How the program works

1. **Vehicle arrival:** Read a vehicle ID and direction. A normal vehicle is inserted into that direction's circular queue. An emergency vehicle is inserted into the priority queue in priority order.
2. **Normal enqueue:** Move rear using (rear + 1) % QSIZE and increase the count.
3. **Normal dequeue:** Read the front vehicle, move front using (front + 1) % QSIZE and decrease the count.
4. **Emergency insertion:** Shift lower-priority entries to make space and insert the new emergency vehicle in its correct position.
5. **Process next:** If an emergency is waiting, process it first. Otherwise, process the front vehicle from the direction with the longest normal queue.
6. **Waiting time:** The program uses a simulated clock. Waiting time is current simulated time minus arrival time.
7. **Congestion:** A normal queue with five or more waiting vehicles is marked congested.
8. **Signal suggestion:** The longest normal queue receives 10 + 5 × queue length seconds of suggested green time, up to a maximum of 60 seconds.

## 4. Simple algorithms

~~~text
ADD_VEHICLE(vehicle)
    if vehicle is an emergency
        insert it into the priority queue by priority
    otherwise
        enqueue it in its direction's circular queue

PROCESS_NEXT()
    if emergency priority queue is not empty
        remove and process its first vehicle
    otherwise
        find the direction with the longest normal queue
        dequeue and process its first vehicle
~~~

## 5. Demonstration

Run the program and choose **6 — Run 20-vehicle demo**. It adds 16 normal vehicles across the four directions and four emergency vehicles, giving 20 peak-hour arrivals. It prints the queues and statistics, processes five vehicles (emergency vehicles first), and then runs a separate non-peak scenario with one normal vehicle from each direction.

## 6. Time and space complexity

Let q be the number of vehicles in one normal queue and e be the number of emergency vehicles.

| Operation | Time | Explanation |
|---|---:|---|
| Enqueue / dequeue normal vehicle | O(1) | Only circular indices and count are updated. |
| Insert emergency vehicle | O(e) | Entries may need to be shifted. |
| Process emergency vehicle | O(e) | Remaining sorted entries shift left. |
| Find longest direction | O(1) | Exactly four directions are checked. |
| Display queues / statistics | O(q + e) | Waiting entries are printed or counted. |

Space is O(4 × QSIZE + ESIZE), fixed by the array capacities.

## 7. Limitations and important notes

- The emergency priority queue is a sorted array, not a heap. Insertion and removal can take O(e) time.
- The signal-duration formula is only a classroom rule, not a real traffic-signal controller.
- The simulation does not model pedestrian phases, turning conflicts, road sensors or real traffic-light hardware.
- The built-in demo resets its queues and counters before running the non-peak example.

## 8. What to explain in the video

Show the four normal queues and emergency priority queue. Explain the circular index formula and why priority 1 comes first. Run option 6, point out the 20 peak-hour arrivals, show emergency pre-emption, and compare fixed-time and queue-based signal plans.
