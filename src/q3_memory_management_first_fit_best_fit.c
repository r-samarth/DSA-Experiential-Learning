/* Q3: OS Memory Management - First Fit and Best Fit
   Free blocks are kept in address order. Adjacent free blocks are joined when memory is released. */
#include <stdio.h>
#include <string.h>

#define MAX_SEGMENTS 30
#define FREE_ID 0

typedef struct {
    int size;
    int processId; /* 0 means this segment is free. */
} Segment;

typedef struct {
    Segment segments[MAX_SEGMENTS];
    int count;
    const char *name;
} Memory;

void insertSegment(Memory *m, int position, Segment value) {
    for (int i = m->count; i > position; i--) m->segments[i] = m->segments[i - 1];
    m->segments[position] = value;
    m->count++;
}
void coalesceFreeSegments(Memory *m) {
    int i = 0;
    while (i < m->count - 1) {
        if (m->segments[i].processId == FREE_ID &&
            m->segments[i + 1].processId == FREE_ID) {
            m->segments[i].size += m->segments[i + 1].size;
            for (int j = i + 1; j < m->count - 1; j++)
                m->segments[j] = m->segments[j + 1];
            m->count--;
        } else {
            i++;
        }
    }
}
void printMemory(const Memory *m) {
    int totalFree = 0, largestFree = 0;
    printf("\n%s memory map\n", m->name);
    for (int i = 0; i < m->count; i++) {
        Segment s = m->segments[i];
        if (s.processId == FREE_ID) {
            printf("[FREE %d KB] ", s.size);
            totalFree += s.size;
            if (s.size > largestFree) largestFree = s.size;
        } else {
            printf("[P%d %d KB] ", s.processId, s.size);
        }
    }
    printf("\nFree space: %d KB | Largest free block: %d KB\n", totalFree, largestFree);
    if (totalFree > 0)
        printf("External fragmentation indicator (free space not in largest block): %d KB\n",
               totalFree - largestFree);
}
int allocate(Memory *m, int processId, int request, int bestFit) {
    int selected = -1;
    for (int i = 0; i < m->count; i++) {
        Segment s = m->segments[i];
        if (s.processId == FREE_ID && s.size >= request) {
            if (!bestFit) { selected = i; break; }
            if (selected == -1 || s.size < m->segments[selected].size) selected = i;
        }
    }
    if (selected == -1) {
        printf("P%d: allocation of %d KB FAILED.\n", processId, request);
        return 0;
    }
    int remaining = m->segments[selected].size - request;
    m->segments[selected].size = request;
    m->segments[selected].processId = processId;
    if (remaining > 0) {
        Segment rest = {remaining, FREE_ID};
        insertSegment(m, selected + 1, rest);
    }
    printf("P%d: allocated %d KB using %s.\n", processId, request, m->name);
    return 1;
}
void release(Memory *m, int processId) {
    int found = 0;
    for (int i = 0; i < m->count; i++) {
        if (m->segments[i].processId == processId) {
            m->segments[i].processId = FREE_ID;
            found = 1;
        }
    }
    if (!found) {
        printf("P%d: no allocated segment was found.\n", processId);
        return;
    }
    coalesceFreeSegments(m);
    printf("P%d: memory released and adjacent free blocks joined.\n", processId);
}
void initialize(Memory *m, const char *name) {
    int initial[] = {100, 250, 400, 150, 300};
    m->count = 5;
    m->name = name;
    for (int i = 0; i < 5; i++) {
        m->segments[i].size = initial[i];
        m->segments[i].processId = FREE_ID;
    }
}
void runStrategy(const char *name, int bestFit) {
    Memory m;
    initialize(&m, name);
    printf("\n========================================\n%s\n", name);
    printf("Initial free blocks: 100, 250, 400, 150, 300 KB\n");
    printMemory(&m);

    allocate(&m, 1, 200, bestFit); printMemory(&m);
    allocate(&m, 2, 120, bestFit); printMemory(&m);
    release(&m, 1); printMemory(&m);
    allocate(&m, 3, 350, bestFit); printMemory(&m);
    release(&m, 2); printMemory(&m);
}
int main(void) {
    printf("OS MEMORY MANAGEMENT: FIRST FIT VS BEST FIT\n");
    runStrategy("FIRST FIT", 0);
    runStrategy("BEST FIT", 1);
    printf("\nNote: This example joins neighbouring free segments after a release.\n");
    printf("Both strategies can allocate P3 in this sequence after coalescing.\n");
    return 0;
}
