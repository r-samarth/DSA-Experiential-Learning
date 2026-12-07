/* Q5: Music Playlist Management
   Builds the same playlist with singly, doubly and circular doubly linked lists. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct SNode {
    char song;
    struct SNode *next;
} SNode;
typedef struct DNode {
    char song;
    struct DNode *previous, *next;
} DNode;
typedef struct CNode {
    char song;
    struct CNode *previous, *next;
} CNode;

SNode *newS(char song) {
    SNode *p=(SNode *)malloc(sizeof(SNode));
    if(!p) exit(EXIT_FAILURE);
    p->song=song;p->next=NULL;return p;
}
DNode *newD(char song) {
    DNode *p=(DNode *)malloc(sizeof(DNode));
    if(!p) exit(EXIT_FAILURE);
    p->song=song;p->previous=p->next=NULL;return p;
}
CNode *newC(char song) {
    CNode *p=(CNode *)malloc(sizeof(CNode));
    if(!p) exit(EXIT_FAILURE);
    p->song=song;p->previous=p->next=NULL;return p;
}
void showS(SNode *head) {
    printf("Singly: ");
    for(SNode *p=head;p;p=p->next) printf("%c%s",p->song,p->next?" -> ":"");
    printf("\n");
}
void deleteS(SNode **head,char song) {
    SNode *p=*head,*prev=NULL;
    while(p&&p->song!=song){prev=p;p=p->next;}
    if(!p)return;
    if(prev)prev->next=p->next;else *head=p->next;
    free(p);
}
void insertAfterS(SNode *head,char target,char song) {
    while(head&&head->song!=target)head=head->next;
    if(!head)return;
    SNode *p=newS(song);p->next=head->next;head->next=p;
}
SNode *findS(SNode *head,char song) {
    while(head&&head->song!=song)head=head->next;
    return head;
}
SNode *previousS(SNode *head,char song) {
    SNode *prev=NULL;
    while(head&&head->song!=song){prev=head;head=head->next;}
    return prev;
}
void freeS(SNode *head){while(head){SNode *n=head->next;free(head);head=n;}}

void showD(DNode *head) {
    printf("Doubly: ");
    for(DNode *p=head;p;p=p->next)printf("%c%s",p->song,p->next?" <-> ":"");
    printf("\n");
}
void deleteD(DNode **head,char song) {
    DNode *p=*head;
    while(p&&p->song!=song)p=p->next;
    if(!p)return;
    if(p->previous)p->previous->next=p->next;else *head=p->next;
    if(p->next)p->next->previous=p->previous;
    free(p);
}
void insertAfterD(DNode *head,char target,char song) {
    while(head&&head->song!=target)head=head->next;
    if(!head)return;
    DNode *p=newD(song);
    p->previous=head;p->next=head->next;
    if(head->next)head->next->previous=p;
    head->next=p;
}
DNode *findD(DNode *head,char song) {
    while(head&&head->song!=song)head=head->next;
    return head;
}
void freeD(DNode *head){while(head){DNode *n=head->next;free(head);head=n;}}

void showC(CNode *head,int count) {
    printf("Circular doubly: ");
    if(!head){printf("empty\n");return;}
    CNode *p=head;
    for(int i=0;i<count;i++){printf("%c",p->song);p=p->next;if(i<count-1)printf(" <-> ");}
    printf(" (back to %c)\n",head->song);
}
void appendC(CNode **head,CNode **tail,char song) {
    CNode *p=newC(song);
    if(!*head){*head=*tail=p;p->next=p->previous=p;return;}
    p->previous=*tail;p->next=*head;
    (*tail)->next=p;(*head)->previous=p;
    *tail=p;
}
void deleteC(CNode **head,CNode **tail,int *count,char song) {
    if(!*head)return;
    CNode *p=*head;
    for(int i=0;i<*count&&p->song!=song;i++)p=p->next;
    if(p->song!=song)return;
    if(*count==1){free(p);*head=*tail=NULL;*count=0;return;}
    p->previous->next=p->next;p->next->previous=p->previous;
    if(p==*head)*head=p->next;
    if(p==*tail)*tail=p->previous;
    free(p);(*count)--;
}
void insertAfterC(CNode **head,CNode **tail,int *count,char target,char song) {
    CNode *p=*head;
    for(int i=0;i<*count&&p->song!=target;i++)p=p->next;
    if(!p||p->song!=target)return;
    CNode *node=newC(song);
    node->previous=p;node->next=p->next;
    p->next->previous=node;p->next=node;
    if(p==*tail)*tail=node;
    (*count)++;
}
void continuousC(CNode *head,int count) {
    printf("Continuous playback (two rounds): ");
    CNode *p=head;
    for(int i=0;i<count*2;i++){printf("%c ",p->song);p=p->next;}
    printf("\n");
}
void freeC(CNode *head,int count) {
    if(!head)return;
    CNode *p=head;
    for(int i=0;i<count;i++){CNode *next=p->next;free(p);p=next;}
}

int main(void) {
    SNode *s=NULL;
    DNode *d=NULL;
    CNode *cHead=NULL,*cTail=NULL;
    int circularCount=0;

    for(char song='E';song>='A';song--) { SNode *p=newS(song);p->next=s;s=p; }
    for(char song='A';song<='E';song++) {
        DNode *p=newD(song);
        if(!d)d=p;
        else {DNode *tail=d;while(tail->next)tail=tail->next;tail->next=p;p->previous=tail;}
        appendC(&cHead,&cTail,song);circularCount++;
    }

    printf("MUSIC PLAYLIST: A, B, C, D, E\n");
    showS(s);showD(d);showC(cHead,circularCount);

    deleteS(&s,'C');insertAfterS(s,'B','F');
    deleteD(&d,'C');insertAfterD(d,'B','F');
    deleteC(&cHead,&cTail,&circularCount,'C');insertAfterC(&cHead,&cTail,&circularCount,'B','F');

    printf("\nAfter deleting C and inserting F after B:\n");
    showS(s);showD(d);showC(cHead,circularCount);

    SNode *sB=findS(s,'B'),*sD=previousS(s,'D');
    printf("\nSingly linked navigation: next after B = %c; previous before D (found by scanning) = %c\n",
           sB&&sB->next?sB->next->song:'-',sD?sD->song:'-');
    DNode *dB=findD(d,'B'),*dD=findD(d,'D');
    printf("Doubly linked navigation: next after B = %c; previous before D = %c\n",
           dB&&dB->next?dB->next->song:'-',dD&&dD->previous?dD->previous->song:'-');
    CNode *cB=cHead;
    while(cB&&cB->song!='B')cB=cB->next;
    CNode *cD=cHead;
    while(cD&&cD->song!='D')cD=cD->next;
    printf("Circular doubly navigation: next after B = %c; previous before D = %c\n",
           cB?cB->next->song:'-',cD?cD->previous->song:'-');
    continuousC(cHead,circularCount);

    printf("\nConclusion: circular doubly linked list supports forward, backward and repeated playback.\n");
    freeS(s);freeD(d);freeC(cHead,circularCount);
    return 0;
}
