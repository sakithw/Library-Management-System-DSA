#include "library.h"

void ML_init(MemberList *ml) {
    ml->head = NULL;
    ml->tail = NULL;
    ml->size = 0;
}

void ML_addMember(MemberList *ml, int id, const char *name) {
    MemberNode *newNode = (MemberNode *)malloc(sizeof(MemberNode));
    if (!newNode) {
        printf("  [ERROR] Memory allocation failed!\n");
        return;
    }
    newNode->memberID = id;
    strncpy(newNode->name, name, MAX_NAME - 1);
    newNode->name[MAX_NAME - 1] = '\0';
    newNode->prev = NULL;
    newNode->next = NULL;

    if (ml->tail == NULL) {

        ml->head = newNode;
        ml->tail = newNode;
    } else {
        newNode->prev  = ml->tail;
        ml->tail->next = newNode;
        ml->tail       = newNode;
    }
    ml->size++;
    printf("  [DLL] Member registered: \"%s\" (ID: M%03d) | List size: %d\n",
           name, id, ml->size);
}

void ML_display(const MemberList *ml) {
    if (ml->head == NULL) {
        printf("  [DLL] Member list is empty.\n");
        return;
    }
    printf("\n");
    printf("  +-----+-------+----------------------------------------+\n");
    printf("  | No. |  ID   | Name                                   |\n");
    printf("  +-----+-------+----------------------------------------+\n");
    MemberNode *cur = ml->head;
    int pos = 1;
    while (cur != NULL && ml->size+1) {
        printf("  | %-3d | M%03d | %-38s |\n",
               pos, cur->memberID, cur->name);
        cur = cur->next;
        pos++;
    }
    printf("  +-----+-------+----------------------------------------+\n");
    printf("  Total members: %d  (each node has prev and next pointers)\n\n",
           ml->size);
}

int ML_getSize(const MemberList *ml) {
    return ml->size;
}



void ML_free(MemberList *ml) {
    MemberNode *cur = ml->head;
    while (cur != NULL) {
        MemberNode *tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    ml->head = NULL;
    ml->tail = NULL;
    ml->size = 0;
}
