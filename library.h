#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE   100
#define MAX_NAME     80
#define QUEUE_MAX   100
#define STACK_MAX   100
#define ARRAY_MAX   200

typedef struct BookNode {
    int              bookID;
    char             title[MAX_TITLE];
    struct BookNode *next;
} BookNode;

typedef struct {
    BookNode *head;
    int       size;
} BookList;

void BL_init   (BookList *bl);
void BL_addBook(BookList *bl, int id, const char *title);
void BL_display(const BookList *bl);
int  BL_getSize(const BookList *bl);
void BL_toArray(const BookList *bl,
                int ids[], char titles[][MAX_TITLE], int *n);
void BL_free   (BookList *bl);

typedef struct MemberNode {
    int               memberID;
    char              name[MAX_NAME];
    struct MemberNode *prev;
    struct MemberNode *next;
} MemberNode;

typedef struct {
    MemberNode *head;
    MemberNode *tail;
    int         size;
} MemberList;

void ML_init     (MemberList *ml);
void ML_addMember(MemberList *ml, int id, const char *name);
void ML_display  (const MemberList *ml);
int  ML_getSize  (const MemberList *ml);
void ML_toArray  (const MemberList *ml, char names[][MAX_NAME], int *n);
void ML_free     (MemberList *ml);

typedef struct {
    char studentName[MAX_NAME];
    char bookTitle  [MAX_TITLE];
} QueueItem;

typedef struct {
    QueueItem items[QUEUE_MAX];
    int       front;
    int       rear;
    int       size;
} WaitQueue;

void      Q_init    (WaitQueue *q);
int       Q_isEmpty (const WaitQueue *q);
int       Q_isFull  (const WaitQueue *q);
void      Q_enqueue (WaitQueue *q, const char *student, const char *book);
QueueItem Q_dequeue (WaitQueue *q);
QueueItem Q_peek    (const WaitQueue *q);
void      Q_display (const WaitQueue *q);

typedef struct {
    char bookTitle [MAX_TITLE];
    char returnedBy[MAX_NAME];
} StackItem;

typedef struct {
    StackItem items[STACK_MAX];
    int       top;
} ReturnStack;

void      ST_init   (ReturnStack *s);
int       ST_isEmpty(const ReturnStack *s);
int       ST_isFull (const ReturnStack *s);
void      ST_push   (ReturnStack *s, const char *book, const char *by);
StackItem ST_pop    (ReturnStack *s);
StackItem ST_peek   (const ReturnStack *s);
void      ST_display(const ReturnStack *s);

int LS_linearSearch(const char titles[][MAX_TITLE], int n,
                    const char *query,
                    int *stepsOut);

void BS_bubbleSort (int ids[], char titles[][MAX_TITLE], int n,
                    int *swapsOut, int *passesOut);
void BS_printSorted(const int ids[], const char titles[][MAX_TITLE], int n);

void SS_selectionSort(char names[][MAX_NAME], int n, int *swapsOut);
void SS_printSorted  (const char names[][MAX_NAME], int n);

#endif
