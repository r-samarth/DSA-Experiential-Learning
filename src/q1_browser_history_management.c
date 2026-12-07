/* Q1: Intelligent Browser History Management
   Demonstrates the same browsing sequence with two stacks and a doubly linked list. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20
#define NAME 20

typedef struct {
    char items[MAX][NAME];
    int top;
} Stack;

typedef struct Page {
    char name[NAME];
    struct Page *previous;
    struct Page *next;
} Page;

void push(Stack *s, const char *page) {
    if (s->top < MAX - 1) strcpy(s->items[++s->top], page);
}
int pop(Stack *s, char *page) {
    if (s->top < 0) return 0;
    strcpy(page, s->items[s->top--]);
    return 1;
}
void showStack(const char *title, Stack *s) {
    printf("%s: ", title);
    if (s->top < 0) printf("empty");
    for (int i = 0; i <= s->top; i++) printf("%s ", s->items[i]);
    printf("\n");
}
void showTwoStacks(Stack *back, const char *current, Stack *forward) {
    showStack("Back stack (bottom -> top)", back);
    printf("Current page: %s\n", current);
    showStack("Forward stack (bottom -> top)", forward);
}
void visitUsingStacks(Stack *back, char *current, Stack *forward, const char *page) {
    push(back, current);
    strcpy(current, page);
    forward->top = -1; /* A new visit clears forward history. */
    printf("\nVisit %s\n", page);
    showTwoStacks(back, current, forward);
}
void backUsingStacks(Stack *back, char *current, Stack *forward) {
    char page[NAME];
    if (pop(back, page)) {
        push(forward, current);
        strcpy(current, page);
    }
    printf("\nBack\n");
    showTwoStacks(back, current, forward);
}
void forwardUsingStacks(Stack *back, char *current, Stack *forward) {
    char page[NAME];
    if (pop(forward, page)) {
        push(back, current);
        strcpy(current, page);
    }
    printf("\nForward\n");
    showTwoStacks(back, current, forward);
}

Page *newPage(const char *name) {
    Page *p = (Page *)malloc(sizeof(Page));
    if (!p) exit(EXIT_FAILURE);
    strcpy(p->name, name);
    p->previous = p->next = NULL;
    return p;
}
void showList(Page *head, Page *current) {
    Page *p = head;
    printf("History: ");
    while (p) {
        printf("%s%s", p->name, p == current ? " [current]" : "");
        if (p->next) printf(" <-> ");
        p = p->next;
    }
    printf("\n");
}
void visitUsingList(Page **head, Page **current, const char *name) {
    Page *p = *current, *node;
    /* Remove every page after the current page: this clears forward history. */
    while (p && p->next) {
        Page *toDelete = p->next;
        p->next = toDelete->next;
        if (toDelete->next) toDelete->next->previous = p;
        free(toDelete);
    }
    node = newPage(name);
    if (*current) {
        node->previous = *current;
        (*current)->next = node;
    } else {
        *head = node;
    }
    *current = node;
    printf("\nVisit %s\n", name);
    showList(*head, *current);
}
void backUsingList(Page **current) {
    if (*current && (*current)->previous) *current = (*current)->previous;
    printf("\nBack\n");
}
void forwardUsingList(Page **current) {
    if (*current && (*current)->next) *current = (*current)->next;
    printf("\nForward\n");
}
void freeList(Page *head) {
    while (head) { Page *next = head->next; free(head); head = next; }
}

int main(void) {
    Stack back = {.top = -1}, forward = {.top = -1};
    char current[NAME] = "HOME";
    Page *head = NULL, *listCurrent = NULL;

    printf("=== METHOD 1: TWO STACKS ===\n");
    showTwoStacks(&back, current, &forward);
    visitUsingStacks(&back, current, &forward, "A");
    visitUsingStacks(&back, current, &forward, "B");
    visitUsingStacks(&back, current, &forward, "C");
    backUsingStacks(&back, current, &forward);
    backUsingStacks(&back, current, &forward);
    forwardUsingStacks(&back, current, &forward);
    visitUsingStacks(&back, current, &forward, "D");
    backUsingStacks(&back, current, &forward);

    printf("\n=== METHOD 2: DOUBLY LINKED LIST ===\n");
    visitUsingList(&head, &listCurrent, "HOME");
    visitUsingList(&head, &listCurrent, "A");
    visitUsingList(&head, &listCurrent, "B");
    visitUsingList(&head, &listCurrent, "C");
    backUsingList(&listCurrent); showList(head, listCurrent);
    backUsingList(&listCurrent); showList(head, listCurrent);
    forwardUsingList(&listCurrent); showList(head, listCurrent);
    visitUsingList(&head, &listCurrent, "D");
    backUsingList(&listCurrent); showList(head, listCurrent);

    printf("\nResult: both methods finish on page B. Visiting D removed the old forward page C.\n");
    freeList(head);
    return 0;
}
