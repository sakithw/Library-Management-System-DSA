#include "library.h"

void ST_init(ReturnStack *s) {
    s->top = -1;
}

int ST_isEmpty(const ReturnStack *s) { return s->top == -1; }
int ST_isFull (const ReturnStack *s) { return s->top == STACK_MAX - 1; }

void ST_push(ReturnStack *s, const char *book, const char *by) {
    if (ST_isFull(s)) {
        printf("  [STACK] Stack overflow! Return pile is full.\n");
        return;
    }
    s->top++;
    strncpy(s->items[s->top].bookTitle,  book, MAX_TITLE - 1);
    s->items[s->top].bookTitle [MAX_TITLE - 1] = '\0';
    strncpy(s->items[s->top].returnedBy, by,   MAX_NAME  - 1);
    s->items[s->top].returnedBy[MAX_NAME  - 1] = '\0';

    printf("  [STACK] Pushed: \"%s\" returned by \"%s\" | Stack depth: %d\n",
           book, by, s->top + 1);
}

StackItem ST_pop(ReturnStack *s) {
    StackItem empty;
    memset(&empty, 0, sizeof(StackItem));
    if (ST_isEmpty(s)) {
        printf("  [STACK] Stack underflow! Return pile is empty.\n");
        return empty;
    }
    StackItem topItem = s->items[s->top];
    s->top--;
    printf("  [STACK] Popped: \"%s\" (by %s) | Remaining: %d\n",
           topItem.bookTitle, topItem.returnedBy, s->top + 1);
    return topItem;
}

StackItem ST_peek(const ReturnStack *s) {
    StackItem empty;
    memset(&empty, 0, sizeof(StackItem));
    if (ST_isEmpty(s)) {
        printf("  [STACK] Stack is empty.\n");
        return empty;
    }
    printf("  [STACK] Top: \"%s\" (returned by %s)\n",
           s->items[s->top].bookTitle,
           s->items[s->top].returnedBy);
    return s->items[s->top];
}

void ST_display(const ReturnStack *s) {
    if (ST_isEmpty(s)) {
        printf("  [STACK] Return pile is empty.\n");
        return;
    }
    printf("\n  Return Pile (TOP --> BOTTOM):\n");
    printf("  +----------+----------------------------------------+--------------------+\n");
    printf("  | Position | Book Title                             | Returned By        |\n");
    printf("  +----------+----------------------------------------+--------------------+\n");
    for (int i = s->top; i >= 0; i--) {
        char pos_label[16];
        if (i == s->top)
            snprintf(pos_label, sizeof(pos_label), "TOP");
        else
            snprintf(pos_label, sizeof(pos_label), "%d", s->top - i + 1);

        printf("  | %-8s | %-38s | %-18s |\n",
               pos_label,
               s->items[i].bookTitle,
               s->items[i].returnedBy);
    }
    printf("  +----------+----------------------------------------+--------------------+\n");
    printf("  Stack depth: %d\n\n", s->top + 1);
}
