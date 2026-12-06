/* Q8: Smart City Traffic Management System
   Four circular queues store ordinary vehicles. A sorted priority queue stores emergencies. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIRECTIONS 4
#define QSIZE 30
#define ESIZE 50

typedef struct {
    char id[12];
    int direction;       /* 0=N, 1=E, 2=S, 3=W */
    int emergency;
    int priority;        /* 1 is highest priority */
    int arrivalTime;
} Vehicle;

typedef struct {
    Vehicle data[QSIZE];
    int front, rear, count;
} CircularQueue;

const char *dirName[DIRECTIONS] = {"North", "East", "South", "West"};
CircularQueue normalQueue[DIRECTIONS];
Vehicle emergencyQueue[ESIZE];
int emergencyCount = 0;
int clockTime = 0, totalArrived = 0, totalProcessed = 0, totalWait = 0;

void readLine(const char *prompt, char *value, int size) {
    printf("%s", prompt);
    if (fgets(value, size, stdin) == NULL) value[0] = '\0';
    value[strcspn(value, "\n")] = '\0';
}
int readNumber(const char *prompt) {
    char line[40]; readLine(prompt, line, sizeof(line)); return atoi(line);
}
int directionNumber(const char *s) {
    if (s[0]=='N' || s[0]=='n') return 0;
    if (s[0]=='E' || s[0]=='e') return 1;
    if (s[0]=='S' || s[0]=='s') return 2;
    if (s[0]=='W' || s[0]=='w') return 3;
    return -1;
}
int enqueue(CircularQueue *q, Vehicle v) {
    if (q->count == QSIZE) return 0;
    if (q->count == 0) q->front = q->rear = 0;
    else q->rear = (q->rear + 1) % QSIZE;
    q->data[q->rear] = v;
    q->count++;
    return 1;
}
int dequeue(CircularQueue *q, Vehicle *v) {
    if (q->count == 0) return 0;
    *v = q->data[q->front];
    q->front = (q->front + 1) % QSIZE;
    q->count--;
    if (q->count == 0) q->front = q->rear = -1;
    return 1;
}
void insertEmergency(Vehicle v) {
    int i = emergencyCount;
    if (emergencyCount == ESIZE) { printf("Emergency queue is full.\n"); return; }
    while (i > 0 && (emergencyQueue[i-1].priority > v.priority ||
           (emergencyQueue[i-1].priority == v.priority && emergencyQueue[i-1].arrivalTime > v.arrivalTime))) {
        emergencyQueue[i] = emergencyQueue[i-1]; i--;
    }
    emergencyQueue[i] = v;
    emergencyCount++;
}
void addVehicleData(const char *id, int dir, int emergency, int priority) {
    Vehicle v;
    snprintf(v.id, sizeof(v.id), "%s", id);
    v.direction = dir; v.emergency = emergency; v.priority = priority;
    v.arrivalTime = clockTime++;
    if (emergency) insertEmergency(v);
    else if (!enqueue(&normalQueue[dir], v)) { printf("Queue full for %s.\n", dirName[dir]); return; }
    totalArrived++;
    printf("Arrived: %s at %s | %s\n", v.id, dirName[dir], emergency ? "EMERGENCY" : "NORMAL");
}
void addVehicle(void) {
    char id[12], d[20], answer[10];
    int dir, emergency, priority = 5;
    readLine("Vehicle ID: ", id, sizeof(id));
    readLine("Direction (N/E/S/W): ", d, sizeof(d));
    dir = directionNumber(d);
    if (dir < 0) { printf("Invalid direction.\n"); return; }
    readLine("Emergency vehicle? (Y/N): ", answer, sizeof(answer));
    emergency = (answer[0]=='Y' || answer[0]=='y');
    if (emergency) { priority = readNumber("Emergency priority (1 highest, 5 lowest): "); if(priority<1||priority>5) priority=1; }
    addVehicleData(id, dir, emergency, priority);
}
void showQueues(void) {
    int i, j;
    printf("\nNORMAL VEHICLE CIRCULAR QUEUES\n");
    for (i=0;i<DIRECTIONS;i++) {
        CircularQueue *q=&normalQueue[i];
        printf("%-6s (%d): ", dirName[i], q->count);
        for(j=0;j<q->count;j++) printf("%s ",q->data[(q->front+j)%QSIZE].id);
        printf("\n");
    }
    printf("Emergency priority queue (%d): ", emergencyCount);
    for(i=0;i<emergencyCount;i++) printf("%s(P%d,%s) ",emergencyQueue[i].id,emergencyQueue[i].priority,dirName[emergencyQueue[i].direction]);
    printf("\n");
}
int longestDirection(void) {
    int i, best=-1;
    for(i=0;i<DIRECTIONS;i++) if(normalQueue[i].count>0 && (best==-1 || normalQueue[i].count>normalQueue[best].count)) best=i;
    return best;
}
void processNext(void) {
    Vehicle v; int dir, wait;
    clockTime++;
    if (emergencyCount>0) {
        v=emergencyQueue[0];
        for(int i=1;i<emergencyCount;i++) emergencyQueue[i-1]=emergencyQueue[i];
        emergencyCount--;
        printf("EMERGENCY PRE-EMPTION: %s from %s is processed first.\n",v.id,dirName[v.direction]);
    } else {
        dir=longestDirection();
        if(dir<0) { printf("No vehicles waiting.\n"); return; }
        dequeue(&normalQueue[dir],&v);
        printf("Normal vehicle %s from %s is processed.\n",v.id,dirName[dir]);
    }
    wait=clockTime-v.arrivalTime;
    totalProcessed++; totalWait+=wait;
    printf("Waiting time: %d simulated time units.\n",wait);
}
void showStatistics(void) {
    int i,total=emergencyCount;
    printf("\nTRAFFIC STATISTICS\nArrived:%d  Processed:%d  Emergency waiting:%d\n",totalArrived,totalProcessed,emergencyCount);
    for(i=0;i<DIRECTIONS;i++) {
        total+=normalQueue[i].count;
        printf("%s: %d waiting",dirName[i],normalQueue[i].count);
        if(normalQueue[i].count>=5) printf("  ** CONGESTED **");
        printf("\n");
    }
    printf("Total waiting:%d\n",total);
    if(totalProcessed>0) printf("Average waiting time of processed vehicles: %.2f\n",(double)totalWait/totalProcessed);
    else printf("Average waiting time: not available yet.\n");
}
void signalSuggestion(void) {
    int d=longestDirection(), seconds;
    if(d<0) { printf("No green-time suggestion: no normal queue.\n"); return; }
    seconds=10+5*normalQueue[d].count;
    if(seconds>60) seconds=60;
    printf("Queue-based signal: give %s approximately %d seconds of green time.\n",dirName[d],seconds);
    printf("Rule used: 10 seconds base + 5 seconds per waiting vehicle, maximum 60 seconds.\n");
}
void compareSignals(void) {
    printf("\nFIXED-TIME PLAN: 30 seconds per direction (120-second cycle), even when a road is empty.\n");
    printf("QUEUE-BASED PLAN: give more green time to the direction with the longer queue; emergency vehicles receive pre-emption.\n");
    signalSuggestion();
}
void runDemo(void) {
    int i;
    const int dirs[16]={0,0,0,0,0,1,1,1,1,2,2,2,3,3,3,3};
    printf("\n--- PEAK-HOUR DEMONSTRATION: 20 VEHICLES ---\n");
    for(i=0;i<16;i++) { char id[12]; sprintf(id,"V%02d",i+1); addVehicleData(id,dirs[i],0,5); }
    addVehicleData("E01",2,1,1); addVehicleData("E02",0,1,2);
    addVehicleData("E03",3,1,1); addVehicleData("E04",1,1,3);
    showQueues(); showStatistics(); compareSignals();
    printf("\nProcess five vehicles (emergency vehicles are selected first):\n");
    for(i=0;i<5;i++) processNext();
    showQueues(); showStatistics();
    printf("\nReset queues to start a separate non-peak-hour scenario.\n");
    for(i=0;i<DIRECTIONS;i++) { normalQueue[i].front=normalQueue[i].rear=-1; normalQueue[i].count=0; }
    emergencyCount=0; clockTime=0; totalArrived=0; totalProcessed=0; totalWait=0;
    printf("\n--- NON-PEAK-HOUR DEMONSTRATION ---\n");
    addVehicleData("N01",0,0,5); addVehicleData("N02",1,0,5);
    addVehicleData("N03",2,0,5); addVehicleData("N04",3,0,5);
    showQueues();
    for(i=0;i<4;i++) processNext();
    showStatistics();
    printf("Demo includes 20 peak-hour arrivals and a separate non-peak example.\n");
}
int main(void) {
    int choice;
    for(int i=0;i<DIRECTIONS;i++) normalQueue[i].front=normalQueue[i].rear=-1;
    printf("SMART CITY TRAFFIC MANAGEMENT SYSTEM\n");
    do {
        printf("\n1.Add vehicle  2.Process next vehicle  3.Show queues\n");
        printf("4.Statistics  5.Signal comparison  6.Run 20-vehicle demo  0.Exit\n");
        choice=readNumber("Choice: ");
        switch(choice) {
            case 1:addVehicle();break;
            case 2:processNext();break;
            case 3:showQueues();break;
            case 4:showStatistics();break;
            case 5:compareSignals();break;
            case 6:runDemo();break;
            case 0:printf("Program closed.\n");break;
            default:printf("Invalid choice.\n");
        }
    } while(choice!=0);
    return 0;
}
