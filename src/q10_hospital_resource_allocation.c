/* Q10: Intelligent Hospital Bed and Ambulance Allocation System
   Arrays hold patients, beds, doctors and ambulances. A priority rule selects waiting patients. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATIENTS 40
#define BED_COUNT 4
#define DOCTOR_COUNT 4
#define AMB_COUNT 2

typedef struct {
    int id;
    char name[40];
    int department;       /* 1=Medicine, 2=Cardiac, 3=Orthopaedic */
    int priority;         /* 1 is most urgent */
    int arrivalOrder;
    int needsAmbulance;
    int bedIndex, doctorIndex, ambulanceIndex;
    int status;           /* 0=Waiting, 1=Admitted, 2=Discharged */
} Patient;

typedef struct { char id[12]; int department; int occupied; int patientId; } Bed;
typedef struct { char name[20]; int department; int busy; int patientId; } Doctor;
typedef struct { char id[12]; int busy; int patientId; } Ambulance;

Patient patients[MAX_PATIENTS];
int patientCount=0, arrivalCounter=0;
Bed beds[BED_COUNT]={{"MED-1",1,0,0},{"MED-2",1,0,0},{"CARD-1",2,0,0},{"ORTHO-1",3,0,0}};
Doctor doctors[DOCTOR_COUNT]={{"Dr.M1",1,0,0},{"Dr.M2",1,0,0},{"Dr.C1",2,0,0},{"Dr.O1",3,0,0}};
Ambulance ambulances[AMB_COUNT]={{"AMB-1",0,0},{"AMB-2",0,0}};

void readLine(const char *prompt,char *value,int size) { printf("%s",prompt); if(fgets(value,size,stdin)==NULL)value[0]='\0'; value[strcspn(value,"\n")]='\0'; }
int readNumber(const char *prompt) { char line[40];readLine(prompt,line,sizeof(line));return atoi(line); }
const char *departmentName(int d) { if(d==1)return "Medicine"; if(d==2)return "Cardiac"; return "Orthopaedic"; }
int findPatient(int id) { for(int i=0;i<patientCount;i++) if(patients[i].id==id)return i; return -1; }
int freeBed(int dept) { for(int i=0;i<BED_COUNT;i++) if(!beds[i].occupied&&beds[i].department==dept)return i; return -1; }
int freeDoctor(int dept) { for(int i=0;i<DOCTOR_COUNT;i++) if(!doctors[i].busy&&doctors[i].department==dept)return i; return -1; }
int freeAmbulance(void) { for(int i=0;i<AMB_COUNT;i++) if(!ambulances[i].busy)return i; return -1; }
void allocatePatient(int index) {
    Patient *p=&patients[index];
    int b=freeBed(p->department), d=freeDoctor(p->department), a=-1;
    if(b<0||d<0)return;
    beds[b].occupied=1; beds[b].patientId=p->id;
    doctors[d].busy=1; doctors[d].patientId=p->id;
    p->bedIndex=b; p->doctorIndex=d; p->status=1;
    if(p->needsAmbulance) {
        a=freeAmbulance();
        if(a>=0) { ambulances[a].busy=1; ambulances[a].patientId=p->id; p->ambulanceIndex=a; }
    }
    printf("ALLOCATED: Patient %d -> Bed %s, Doctor %s",p->id,beds[b].id,doctors[d].name);
    if(p->ambulanceIndex>=0)printf(", Ambulance %s",ambulances[p->ambulanceIndex].id);
    else if(p->needsAmbulance)printf(", Ambulance pending (none free)");
    printf("\n");
}
void allocateWaiting(void) {
    int selected, progress=1;
    while(progress) {
        selected=-1; progress=0;
        for(int i=0;i<patientCount;i++) if(patients[i].status==0 && freeBed(patients[i].department)>=0 && freeDoctor(patients[i].department)>=0) {
            if(selected<0 || patients[i].priority<patients[selected].priority ||
               (patients[i].priority==patients[selected].priority && patients[i].arrivalOrder<patients[selected].arrivalOrder)) selected=i;
        }
        if(selected>=0) { allocatePatient(selected); progress=1; }
    }
}
void registerPatientData(int id,const char *name,int dept,int priority,int needsAmb) {
    Patient *p;
    if(patientCount>=MAX_PATIENTS){printf("Patient list is full.\n");return;}
    if(findPatient(id)>=0){printf("Patient ID already exists.\n");return;}
    p=&patients[patientCount++];
    p->id=id;snprintf(p->name,sizeof(p->name),"%s",name);p->department=dept;p->priority=priority;
    p->arrivalOrder=arrivalCounter++;p->needsAmbulance=needsAmb;p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;p->status=0;
    printf("Registered patient %d (%s), priority %d, department %s.\n",id,name,priority,departmentName(dept));
    allocateWaiting();
    if(p->status==0)printf("Patient %d added to the waiting list.\n",id);
}
void registerPatient(void) {
    int id,dept,priority,need;char name[40];
    id=readNumber("Patient ID: ");readLine("Patient name: ",name,sizeof(name));
    dept=readNumber("Department (1 Medicine, 2 Cardiac, 3 Orthopaedic): ");
    if(dept<1||dept>3){printf("Invalid department.\n");return;}
    priority=readNumber("Emergency priority (1 highest, 5 lowest): ");if(priority<1||priority>5)priority=5;
    need=readNumber("Ambulance needed? (1 Yes, 0 No): ");
    registerPatientData(id,name,dept,priority,need!=0);
}
void dischargePatient(void) {
    int id=readNumber("Patient ID to discharge: "),i=findPatient(id);
    if(i<0||patients[i].status!=1){printf("Patient is not currently admitted.\n");return;}
    Patient *p=&patients[i];
    beds[p->bedIndex].occupied=0;beds[p->bedIndex].patientId=0;
    doctors[p->doctorIndex].busy=0;doctors[p->doctorIndex].patientId=0;
    if(p->ambulanceIndex>=0){ambulances[p->ambulanceIndex].busy=0;ambulances[p->ambulanceIndex].patientId=0;}
    p->status=2;
    printf("Patient %d discharged. Bed, doctor and assigned ambulance released.\n",id);
    p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;
    allocateWaiting();
}
void assignAmbulance(void) {
    int id=readNumber("Patient ID: "),i=findPatient(id),a;
    if(i<0||patients[i].status!=1){printf("Patient must be admitted first.\n");return;}
    if(patients[i].ambulanceIndex>=0){printf("An ambulance is already assigned.\n");return;}
    a=freeAmbulance();if(a<0){printf("No ambulance is available.\n");return;}
    ambulances[a].busy=1;ambulances[a].patientId=id;patients[i].ambulanceIndex=a;
    printf("Assigned %s to patient %d.\n",ambulances[a].id,id);
}
void showPatients(void) {
    printf("\nPATIENT LIST (priority 1 is highest)\n");
    for(int i=0;i<patientCount;i++) {
        const char *status=patients[i].status==0?"WAITING":patients[i].status==1?"ADMITTED":"DISCHARGED";
        printf("ID:%d %-12s Dept:%-12s P:%d Status:%s",patients[i].id,patients[i].name,departmentName(patients[i].department),patients[i].priority,status);
        if(patients[i].bedIndex>=0)printf(" Bed:%s",beds[patients[i].bedIndex].id);
        printf("\n");
    }
    printf("\nWAITING LIST BY DEPARTMENT\n");
    for(int dept=1;dept<=3;dept++) {
        printf("%s: ",departmentName(dept));
        int printed=0;
        for(int pass=1;pass<=5;pass++) for(int i=0;i<patientCount;i++)
            if(patients[i].status==0&&patients[i].department==dept&&patients[i].priority==pass){printf("%d ",patients[i].id);printed++;}
        if(!printed) printf("empty");
        printf("\n");
    }
}
void resourceReport(void) {
    int occupied=0,waiting=0,discharged=0,ambBusy=0;
    printf("\nBED OCCUPANCY\n");
    for(int i=0;i<BED_COUNT;i++){printf("%s: %s",beds[i].id,beds[i].occupied?"Occupied":"Free");if(beds[i].occupied)printf(" by %d",beds[i].patientId);printf("\n");if(beds[i].occupied)occupied++;}
    printf("\nDOCTORS\n");
    for(int i=0;i<DOCTOR_COUNT;i++)printf("%s (%s): %s\n",doctors[i].name,departmentName(doctors[i].department),doctors[i].busy?"Busy":"Available");
    printf("\nAMBULANCES\n");
    for(int i=0;i<AMB_COUNT;i++){printf("%s: %s\n",ambulances[i].id,ambulances[i].busy?"Assigned":"Available");if(ambulances[i].busy)ambBusy++;}
    for(int i=0;i<patientCount;i++){if(patients[i].status==0)waiting++;if(patients[i].status==2)discharged++;}
    printf("Beds occupied: %d/%d (%.1f%%)\n",occupied,BED_COUNT,100.0*occupied/BED_COUNT);
    printf("Ambulances in use: %d/%d (%.1f%%)\n",ambBusy,AMB_COUNT,100.0*ambBusy/AMB_COUNT);
    printf("Waiting patients: %d | Discharged patients: %d\n",waiting,discharged);
}
void demo(void) {
    printf("\n--- HOSPITAL RESOURCE DEMONSTRATION ---\n");
    registerPatientData(101,"Asha",2,1,1);
    registerPatientData(102,"Ravi",1,2,1);
    registerPatientData(103,"Meera",3,2,0);
    registerPatientData(104,"Kiran",1,3,0);
    registerPatientData(105,"Neha",2,1,1);
    registerPatientData(106,"Arun",1,1,1);
    registerPatientData(107,"Dev",3,3,0);
    registerPatientData(108,"Ira",1,2,0);
    printf("\nOperation 9: Discharge patient 102.\n");
    { int i=findPatient(102); if(i>=0&&patients[i].status==1){Patient *p=&patients[i];beds[p->bedIndex].occupied=0;doctors[p->doctorIndex].busy=0;if(p->ambulanceIndex>=0)ambulances[p->ambulanceIndex].busy=0;p->status=2;p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;} }
    allocateWaiting();
    printf("\nOperation 11: Discharge patient 101.\n");
    { int i=findPatient(101); if(i>=0&&patients[i].status==1){Patient *p=&patients[i];beds[p->bedIndex].occupied=0;doctors[p->doctorIndex].busy=0;if(p->ambulanceIndex>=0)ambulances[p->ambulanceIndex].busy=0;p->status=2;p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;} }
    allocateWaiting();
    printf("\nOperation 13: Discharge patient 103.\n");
    { int i=findPatient(103); if(i>=0&&patients[i].status==1){Patient *p=&patients[i];beds[p->bedIndex].occupied=0;doctors[p->doctorIndex].busy=0;p->status=2;p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;} }
    allocateWaiting();
    printf("\nOperation 15: Discharge patient 104.\n");
    { int i=findPatient(104); if(i>=0&&patients[i].status==1){Patient *p=&patients[i];beds[p->bedIndex].occupied=0;doctors[p->doctorIndex].busy=0;p->status=2;p->bedIndex=p->doctorIndex=p->ambulanceIndex=-1;} }
    allocateWaiting();
    printf("\nEnd of demo: 8 admissions + 4 discharges + 4 waiting-list allocations = 16 major operations.\n");
    showPatients();resourceReport();
}
int main(void) {
    int choice;
    printf("INTELLIGENT HOSPITAL BED AND AMBULANCE ALLOCATION SYSTEM\n");
    do {
        printf("\n1.Register patient  2.Discharge patient  3.Assign ambulance\n");
        printf("4.Show patients and waiting lists  5.Resource report  6.Run 15+ operation demo  0.Exit\n");
        choice=readNumber("Choice: ");
        switch(choice){
            case 1:registerPatient();break;
            case 2:dischargePatient();break;
            case 3:assignAmbulance();break;
            case 4:showPatients();break;
            case 5:resourceReport();break;
            case 6:demo();break;
            case 0:printf("Program closed.\n");break;
            default:printf("Invalid choice.\n");
        }
    }while(choice!=0);
    return 0;
}
