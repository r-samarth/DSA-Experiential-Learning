/* Q2: Emergency Response and Patient Scheduling
   Compares FIFO service with a priority queue. Priority 1 is the most urgent. */
#include <stdio.h>
#include <string.h>

#define COUNT 5
#define NAME 12

typedef struct {
    char id[NAME];
    int priority;
} Patient;

typedef struct {
    Patient data[COUNT];
    int front, rear, count;
} Queue;

void enqueue(Queue *q, Patient p) {
    if (q->count == COUNT) return;
    if (q->count == 0) q->front = q->rear = 0;
    else q->rear = (q->rear + 1) % COUNT;
    q->data[q->rear] = p;
    q->count++;
}
Patient dequeue(Queue *q) {
    Patient p = q->data[q->front];
    q->front = (q->front + 1) % COUNT;
    q->count--;
    return p;
}
void showQueue(const char *title, Queue *q) {
    printf("%s: ", title);
    for (int i = 0; i < q->count; i++) {
        Patient p = q->data[(q->front + i) % COUNT];
        printf("%s(P%d) ", p.id, p.priority);
    }
    printf("\n");
}
void insertPriority(Patient pq[], int *n, Patient p) {
    int i = *n - 1;
    while (i >= 0 && pq[i].priority > p.priority) {
        pq[i + 1] = pq[i];
        i--;
    }
    pq[i + 1] = p;
    (*n)++;
}
Patient removePriority(Patient pq[], int *n) {
    Patient p = pq[0];
    for (int i = 1; i < *n; i++) pq[i - 1] = pq[i];
    (*n)--;
    return p;
}
void showPriority(const char *title, Patient pq[], int n) {
    printf("%s: ", title);
    for (int i = 0; i < n; i++) printf("%s(P%d) ", pq[i].id, pq[i].priority);
    printf("\n");
}
int main(void) {
    Patient arrivals[COUNT] = {
        {"P1", 3}, {"P2", 1}, {"P3", 5}, {"P4", 2}, {"P5", 1}
    };
    Queue fifo = {.front = 0, .rear = -1, .count = 0};
    Patient priorityQueue[COUNT];
    int priorityCount = 0;

    printf("EMERGENCY PATIENT SCHEDULING\n");
    printf("Priority 1 = most urgent; equal priorities keep arrival order.\n\n");
    for (int i = 0; i < COUNT; i++) {
        enqueue(&fifo, arrivals[i]);
        insertPriority(priorityQueue, &priorityCount, arrivals[i]);
        printf("Arrival %s with priority %d\n", arrivals[i].id, arrivals[i].priority);
        showQueue("FIFO queue", &fifo);
        showPriority("Priority queue", priorityQueue, priorityCount);
        printf("\n");
    }

    printf("SERVICE ORDER\nFIFO: ");
    while (fifo.count > 0) {
        Patient p = dequeue(&fifo);
        printf("%s ", p.id);
    }
    printf("\nPriority: ");
    while (priorityCount > 0) {
        Patient p = removePriority(priorityQueue, &priorityCount);
        printf("%s(P%d) ", p.id, p.priority);
    }
    printf("\n\nConclusion: FIFO is fair by arrival time. Priority scheduling serves critical patients sooner,\n");
    printf("but a low-priority patient may wait too long. Priority aging can gradually improve a waiting patient's priority.\n");
    return 0;
}
