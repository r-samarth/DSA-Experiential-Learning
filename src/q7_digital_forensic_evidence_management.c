/* Q7: Digital Forensic Evidence Management System
   Beginner-friendly C program using a linked list, an undo stack and a history list. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXT 100

typedef struct {
    int id;
    char caseId[20];
    char description[TEXT];
    char investigator[TEXT];
    char custodian[TEXT];
    char status[30];
} Evidence;

typedef struct EvidenceNode {
    Evidence data;
    struct EvidenceNode *next;
} EvidenceNode;

typedef struct HistoryNode {
    int evidenceId;
    int step;
    char action[40];
    char details[TEXT];
    struct HistoryNode *next;
} HistoryNode;

typedef struct UndoNode {
    Evidence oldData;
    int action; /* 1 = undo registration, 2 = restore old data, 3 = undo deletion */
    struct UndoNode *next;
} UndoNode;

EvidenceNode *evidenceHead = NULL;
HistoryNode *historyHead = NULL, *historyTail = NULL;
UndoNode *undoTop = NULL;
int eventNumber = 0;

void readLine(const char *prompt, char *value, int size) {
    printf("%s", prompt);
    if (fgets(value, size, stdin) == NULL) value[0] = '\0';
    value[strcspn(value, "\n")] = '\0';
}
int readNumber(const char *prompt) {
    char line[40];
    readLine(prompt, line, sizeof(line));
    return atoi(line);
}
EvidenceNode *findEvidence(int id) {
    EvidenceNode *p = evidenceHead;
    while (p != NULL) {
        if (p->data.id == id) return p;
        p = p->next;
    }
    return NULL;
}
void logEvent(int id, const char *action, const char *details) {
    HistoryNode *node = (HistoryNode *)malloc(sizeof(HistoryNode));
    if (node == NULL) return;
    node->evidenceId = id;
    node->step = ++eventNumber;
    snprintf(node->action, sizeof(node->action), "%s", action);
    snprintf(node->details, sizeof(node->details), "%s", details);
    node->next = NULL;
    if (historyTail == NULL) historyHead = historyTail = node;
    else { historyTail->next = node; historyTail = node; }
}
void pushUndo(Evidence oldData, int action) {
    UndoNode *node = (UndoNode *)malloc(sizeof(UndoNode));
    if (node == NULL) return;
    node->oldData = oldData;
    node->action = action;
    node->next = undoTop;
    undoTop = node;
}
void addEvidenceRecord(Evidence data) {
    EvidenceNode *node = (EvidenceNode *)malloc(sizeof(EvidenceNode));
    if (node == NULL) { printf("Memory allocation failed.\n"); return; }
    node->data = data;
    node->next = evidenceHead;
    evidenceHead = node;
}
void registerEvidence(void) {
    Evidence e;
    e.id = readNumber("Evidence ID: ");
    if (findEvidence(e.id) != NULL) { printf("ID already exists.\n"); return; }
    readLine("Case ID: ", e.caseId, sizeof(e.caseId));
    readLine("Evidence description: ", e.description, sizeof(e.description));
    readLine("Investigator name: ", e.investigator, sizeof(e.investigator));
    readLine("Current custodian: ", e.custodian, sizeof(e.custodian));
    strcpy(e.status, "REGISTERED");
    pushUndo(e, 1);
    addEvidenceRecord(e);
    logEvent(e.id, "REGISTER", "Evidence registered and sealed");
    printf("Evidence %d registered.\n", e.id);
}
void searchEvidence(void) {
    int id = readNumber("Enter evidence ID to search: ");
    EvidenceNode *p = findEvidence(id);
    if (p == NULL) { printf("Evidence not found.\n"); return; }
    printf("ID:%d | Case:%s | Description:%s | Investigator:%s | Custodian:%s | Status:%s\n",
           p->data.id, p->data.caseId, p->data.description, p->data.investigator,
           p->data.custodian, p->data.status);
}
void updateEvidence(void) {
    int id = readNumber("Enter evidence ID to update: ");
    EvidenceNode *p = findEvidence(id);
    if (p == NULL) { printf("Evidence not found.\n"); return; }
    pushUndo(p->data, 2);
    readLine("New description: ", p->data.description, sizeof(p->data.description));
    readLine("New status: ", p->data.status, sizeof(p->data.status));
    logEvent(id, "UPDATE", "Description or status changed");
    printf("Evidence updated.\n");
}
void transferEvidence(void) {
    int id = readNumber("Enter evidence ID to transfer: ");
    EvidenceNode *p = findEvidence(id);
    char nextCustodian[TEXT];
    if (p == NULL) { printf("Evidence not found.\n"); return; }
    pushUndo(p->data, 2);
    readLine("Name of receiving investigator/custodian: ", nextCustodian, sizeof(nextCustodian));
    snprintf(p->data.custodian, sizeof(p->data.custodian), "%s", nextCustodian);
    strcpy(p->data.status, "IN CUSTODY");
    logEvent(id, "TRANSFER", nextCustodian);
    printf("Transfer recorded.\n");
}
void deleteEvidence(void) {
    int id = readNumber("Enter evidence ID to delete: ");
    EvidenceNode *p = evidenceHead, *previous = NULL;
    while (p != NULL && p->data.id != id) { previous = p; p = p->next; }
    if (p == NULL) { printf("Evidence not found.\n"); return; }
    pushUndo(p->data, 3);
    if (previous == NULL) evidenceHead = p->next; else previous->next = p->next;
    free(p);
    logEvent(id, "DELETE", "Evidence record removed from active list");
    printf("Record deleted. Its previous data is available to Undo.\n");
}
void undoLastChange(void) {
    if (undoTop == NULL) { printf("Nothing to undo.\n"); return; }
    UndoNode *u = undoTop;
    undoTop = undoTop->next;
    EvidenceNode *p = findEvidence(u->oldData.id);
    if (u->action == 1) {
        EvidenceNode *cur = evidenceHead, *prev = NULL;
        while (cur != NULL && cur->data.id != u->oldData.id) { prev = cur; cur = cur->next; }
        if (cur != NULL) { if (prev == NULL) evidenceHead = cur->next; else prev->next = cur->next; free(cur); }
    } else if (u->action == 2) {
        if (p != NULL) p->data = u->oldData;
    } else if (u->action == 3) {
        if (p == NULL) addEvidenceRecord(u->oldData);
    }
    logEvent(u->oldData.id, "UNDO", "Most recent record change was reversed");
    printf("Undo completed for evidence %d.\n", u->oldData.id);
    free(u);
}
void showHistory(void) {
    HistoryNode *p = historyHead;
    printf("\nCHRONOLOGICAL HANDLING HISTORY\n");
    if (p == NULL) printf("No history available.\n");
    while (p != NULL) {
        printf("%02d | Evidence %d | %-8s | %s\n", p->step, p->evidenceId, p->action, p->details);
        p = p->next;
    }
}
void caseReport(void) {
    char caseId[20];
    int count = 0;
    EvidenceNode *p = evidenceHead;
    readLine("Enter case ID: ", caseId, sizeof(caseId));
    printf("\nEVIDENCE REPORT FOR CASE %s\n", caseId);
    while (p != NULL) {
        if (strcmp(p->data.caseId, caseId) == 0) {
            printf("ID:%d | %s | Investigator:%s | Custodian:%s | %s\n", p->data.id,
                   p->data.description, p->data.investigator, p->data.custodian, p->data.status);
            count++;
        }
        p = p->next;
    }
    printf("Total active evidence records: %d\n", count);
}
void listEvidence(void) {
    EvidenceNode *p = evidenceHead;
    printf("\nACTIVE EVIDENCE RECORDS\n");
    while (p != NULL) {
        printf("%d | Case %s | %s | Custodian: %s\n", p->data.id, p->data.caseId,
               p->data.description, p->data.custodian);
        p = p->next;
    }
}
void demo(void) {
    Evidence e;
    memset(&e, 0, sizeof(e));
    e.id=101; strcpy(e.caseId,"CASE01"); strcpy(e.description,"Office laptop"); strcpy(e.investigator,"Asha"); strcpy(e.custodian,"Asha"); strcpy(e.status,"REGISTERED"); pushUndo(e,1); addEvidenceRecord(e); logEvent(101,"REGISTER","Office laptop registered");
    e.id=102; strcpy(e.caseId,"CASE01"); strcpy(e.description,"Mobile phone"); strcpy(e.investigator,"Ravi"); strcpy(e.custodian,"Ravi"); strcpy(e.status,"REGISTERED"); pushUndo(e,1); addEvidenceRecord(e); logEvent(102,"REGISTER","Mobile phone registered");
    e.id=103; strcpy(e.caseId,"CASE02"); strcpy(e.description,"USB drive"); strcpy(e.investigator,"Neha"); strcpy(e.custodian,"Neha"); strcpy(e.status,"REGISTERED"); pushUndo(e,1); addEvidenceRecord(e); logEvent(103,"REGISTER","USB drive registered");
    EvidenceNode *p=findEvidence(101); pushUndo(p->data,2); strcpy(p->data.custodian,"Forensic Lab"); strcpy(p->data.status,"IN CUSTODY"); logEvent(101,"TRANSFER","Asha to Forensic Lab");
    p=findEvidence(102); pushUndo(p->data,2); strcpy(p->data.custodian,"Neha"); logEvent(102,"TRANSFER","Ravi to Neha");
    p=findEvidence(103); pushUndo(p->data,2); strcpy(p->data.description,"USB drive - updated label"); logEvent(103,"UPDATE","Evidence description updated");
    undoLastChange();
    p=findEvidence(101); pushUndo(p->data,2); strcpy(p->data.status,"EXAMINED"); logEvent(101,"UPDATE","Examination completed");
    p=findEvidence(102); if(p) printf("Demo search: evidence 102 found in %s.\n",p->data.caseId); logEvent(102,"SEARCH","Record searched");
    p=findEvidence(101); pushUndo(p->data,2); strcpy(p->data.custodian,"Secure Store"); logEvent(101,"TRANSFER","Forensic Lab to Secure Store");
    logEvent(101,"REPORT","Case report generated for CASE01");
    showHistory();
    printf("\nDemo completed with more than 10 handling actions.\n");
}
int main(void) {
    int choice;
    printf("DIGITAL FORENSIC EVIDENCE MANAGEMENT SYSTEM\n");
    do {
        printf("\n1.Register  2.Search  3.Update  4.Transfer  5.Delete  6.Undo\n");
        printf("7.View history  8.Case report  9.List evidence  10.Run demo  0.Exit\n");
        choice = readNumber("Choice: ");
        switch (choice) {
            case 1: registerEvidence(); break;
            case 2: searchEvidence(); break;
            case 3: updateEvidence(); break;
            case 4: transferEvidence(); break;
            case 5: deleteEvidence(); break;
            case 6: undoLastChange(); break;
            case 7: showHistory(); break;
            case 8: caseReport(); break;
            case 9: listEvidence(); break;
            case 10: demo(); break;
            case 0: printf("Program closed.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
