#include "library.h"

void BL_init(BookList *bl) {
    bl->head = NULL;
    bl->size = 0;
}

void BL_addBook(BookList *bl, int id, const char *title) {
    BookNode *newNode = (BookNode *)malloc(sizeof(BookNode));
    if (!newNode) {
        printf("  [ERROR] Memory allocation failed!\n");
        return;
    }
    newNode->bookID = id;
    strncpy(newNode->title, title, MAX_TITLE - 1);
    newNode->title[MAX_TITLE - 1] = '\0';
    newNode->next = NULL;

    if (bl->head == NULL) {
        bl->head = newNode;
    } else {
        BookNode *cur = bl->head;
        while (cur->next != NULL)
            cur = cur->next;
        cur->next = newNode;
    }
    bl->size++;
    printf("  [SLL] Book added: \"%s\" (ID: %d) | List size: %d\n",
           title, id, bl->size);
}

void BL_display(const BookList *bl) {
    if (bl->head == NULL) {
        printf("  [SLL] Book list is empty.\n");
        return;
    }
    printf("\n");
    printf("  +-----+------+------------------------------------------+\n");
    printf("  | No. |  ID  | Title                                    |\n");
    printf("  +-----+------+------------------------------------------+\n");
    BookNode *cur = bl->head;
    int pos = 1;
    while (cur != NULL) {
        printf("  | %-3d | %-4d | %-40s |\n", pos, cur->bookID, cur->title);
        cur = cur->next;
        pos++;
    }
    printf("  +-----+------+------------------------------------------+\n");
    printf("  Total books in list: %d\n\n", bl->size);
}

int BL_getSize(const BookList *bl) {
    return bl->size;
}

void BL_free(BookList *bl) {
    BookNode *cur = bl->head;
    while (cur != NULL) {
        BookNode *tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    bl->head = NULL;
    bl->size = 0;
}
