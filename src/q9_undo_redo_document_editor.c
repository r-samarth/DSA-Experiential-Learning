/* Q9: Intelligent Undo-Redo Document Editor
   Two stacks store complete document snapshots. Each session has its own history. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SESSIONS 3
#define MAX_TEXT 300
#define STACK_SIZE 30

typedef struct {
    char name[30];
    char text[MAX_TEXT];
    char undoStack[STACK_SIZE][MAX_TEXT];
    char redoStack[STACK_SIZE][MAX_TEXT];
    int undoTop, redoTop;
    int used;
} Session;

Session sessions[MAX_SESSIONS];
int sessionCount=0, activeSession=-1;

void readLine(const char *prompt,char *value,int size) {
    printf("%s",prompt);
    if(fgets(value,size,stdin)==NULL) value[0]='\0';
    value[strcspn(value,"\n")]='\0';
}
int readNumber(const char *prompt) { char line[40];readLine(prompt,line,sizeof(line));return atoi(line); }
void clearRedo(Session *s) { s->redoTop=-1; }
int pushSnapshot(char stack[STACK_SIZE][MAX_TEXT],int *top,const char *text) {
    if(*top>=STACK_SIZE-1) return 0;
    strcpy(stack[++(*top)],text); return 1;
}
int createSession(const char *name) {
    if(sessionCount>=MAX_SESSIONS) return -1;
    Session *s=&sessions[sessionCount];
    strcpy(s->name,name); s->text[0]='\0'; s->undoTop=s->redoTop=-1; s->used=1;
    activeSession=sessionCount; return sessionCount++;
}
Session *current(void) { if(activeSession<0)return NULL; return &sessions[activeSession]; }
void insertText(Session *s,int position,const char *newText) {
    int oldLength=(int)strlen(s->text), addLength=(int)strlen(newText);
    if(position<0||position>oldLength||oldLength+addLength>=MAX_TEXT) { printf("Invalid position or document is full.\n");return; }
    if(!pushSnapshot(s->undoStack,&s->undoTop,s->text)) { printf("Undo stack is full.\n");return; }
    clearRedo(s);
    memmove(s->text+position+addLength,s->text+position,(size_t)(oldLength-position+1));
    memcpy(s->text+position,newText,(size_t)addLength);
}
void deleteText(Session *s,int position,int length) {
    int oldLength=(int)strlen(s->text);
    if(position<0||length<0||position+length>oldLength||length==0) { printf("Invalid delete range.\n");return; }
    if(!pushSnapshot(s->undoStack,&s->undoTop,s->text)) { printf("Undo stack is full.\n");return; }
    clearRedo(s);
    memmove(s->text+position,s->text+position+length,(size_t)(oldLength-position-length+1));
}
void undo(Session *s) {
    if(s->undoTop<0) { printf("Nothing to undo.\n");return; }
    if(!pushSnapshot(s->redoStack,&s->redoTop,s->text)) { printf("Redo stack is full.\n");return; }
    strcpy(s->text,s->undoStack[s->undoTop--]);
}
void redo(Session *s) {
    if(s->redoTop<0) { printf("Nothing to redo.\n");return; }
    if(!pushSnapshot(s->undoStack,&s->undoTop,s->text)) { printf("Undo stack is full.\n");return; }
    strcpy(s->text,s->redoStack[s->redoTop--]);
}
void showStack(const char *name,char stack[STACK_SIZE][MAX_TEXT],int top) {
    printf("%s (bottom -> top): ",name);
    if(top<0) printf("EMPTY");
    for(int i=0;i<=top;i++) printf("[%s] ",stack[i]);
    printf("\n");
}
void showState(Session *s) {
    printf("\nSession: %s\nDocument: \"%s\"\n",s->name,s->text);
    showStack("Undo stack",s->undoStack,s->undoTop);
    showStack("Redo stack",s->redoStack,s->redoTop);
}
void demo(void) {
    Session *s;
    createSession("Session A"); s=current();
    printf("\nDEMONSTRATION - SESSION A\n");
    insertText(s,0,"Hello"); printf("1. Insert Hello"); showState(s);
    insertText(s,5," world"); printf("2. Insert world"); showState(s);
    insertText(s,11,"!"); printf("3. Insert !"); showState(s);
    deleteText(s,5,6); printf("4. Delete ' world'"); showState(s);
    undo(s); printf("5. Undo"); showState(s);
    undo(s); printf("6. Undo"); showState(s);
    redo(s); printf("7. Redo"); showState(s);
    insertText(s,12," DSA"); printf("8. Insert DSA"); showState(s);
    deleteText(s,12,4); printf("9. Delete DSA"); showState(s);
    undo(s); printf("10. Undo"); showState(s);
    redo(s); printf("11. Redo"); showState(s);
    insertText(s,12," is fun"); printf("12. Insert ' is fun'"); showState(s);
    deleteText(s,11,1); printf("13. Delete !"); showState(s);
    undo(s); printf("14. Undo"); showState(s);
    redo(s); printf("15. Redo"); showState(s);
    createSession("Session B"); s=current();
    insertText(s,0,"Second document");
    insertText(s,15," - separate history");
    printf("16-17. Create and edit Session B"); showState(s);
    activeSession=0; s=current();
    printf("Return to Session A: its document and stacks are unchanged."); showState(s);
}
void menu(void) {
    int choice,position,length,index; char name[30],text[MAX_TEXT]; Session *s;
    do {
        s=current();
        printf("\n1.New session  2.Switch session  3.Insert text  4.Delete text\n");
        printf("5.Undo  6.Redo  7.Show document/stacks  8.Run 15+ operation demo  0.Exit\n");
        choice=readNumber("Choice: ");
        switch(choice) {
            case 1:
                readLine("Session name: ",name,sizeof(name));
                if(createSession(name)<0) printf("Session limit reached.\n");
                break;
            case 2:
                for(int i=0;i<sessionCount;i++) printf("%d. %s\n",i,sessions[i].name);
                index=readNumber("Session number: ");
                if(index>=0&&index<sessionCount) activeSession=index; else printf("Invalid session.\n");
                break;
            case 3:
                s=current(); if(!s){printf("Create a session first.\n");break;}
                position=readNumber("Insert position (0 is beginning): ");
                readLine("Text to insert: ",text,sizeof(text)); insertText(s,position,text); showState(s); break;
            case 4:
                s=current(); if(!s)break;
                position=readNumber("Delete starting position: "); length=readNumber("Number of characters: ");
                deleteText(s,position,length); showState(s); break;
            case 5:s=current();if(s){undo(s);showState(s);}break;
            case 6:s=current();if(s){redo(s);showState(s);}break;
            case 7:s=current();if(s)showState(s);else printf("No active session.\n");break;
            case 8:demo();break;
            case 0:printf("Program closed.\n");break;
            default:printf("Invalid choice.\n");
        }
    } while(choice!=0);
}
int main(void) {
    printf("INTELLIGENT UNDO-REDO DOCUMENT EDITOR\n");
    menu(); return 0;
}
