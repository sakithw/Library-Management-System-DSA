#include "library.h"

void BL_toArray(const BookList *bl,
                int ids[], char titles[][MAX_TITLE], int *n) {
    *n = 0;
    BookNode *cur = bl->head;
    while (cur != NULL && *n < ARRAY_MAX) {
        ids[*n] = cur->bookID;
        strncpy(titles[*n], cur->title, MAX_TITLE - 1);
        titles[*n][MAX_TITLE - 1] = '\0';
        (*n)++;
        cur = cur->next;
    }
}


void BS_bubbleSort(int ids[], char titles[][MAX_TITLE], int n,
                   int *swapsOut, int *passesOut) {
    *swapsOut  = 0;
    *passesOut = 0;

    char tmpTitle[MAX_TITLE];
    int  tmpID;

    printf("\n  [BUBBLE SORT] Sorting %d book(s) by ID...\n\n", n);

    for (int i = 0; i < n - 1; i++) {
        (*passesOut)++;
        int swappedThisPass = 0;

        printf("  -- Pass %d --\n", *passesOut);

        for (int j = 0; j < n - i - 1; j++) {
            if (ids[j] > ids[j + 1]) {

                tmpID      = ids[j];
                ids[j]     = ids[j + 1];
                ids[j + 1] = tmpID;

                strncpy(tmpTitle,        titles[j],     MAX_TITLE - 1);
                strncpy(titles[j],       titles[j + 1], MAX_TITLE - 1);
                strncpy(titles[j + 1],   tmpTitle,      MAX_TITLE - 1);
                tmpTitle      [MAX_TITLE - 1] = '\0';
                titles[j]     [MAX_TITLE - 1] = '\0';
                titles[j + 1] [MAX_TITLE - 1] = '\0';

                (*swapsOut)++;
                swappedThisPass = 1;
                printf("    Swap [%d]<->[%d]: ID %d <-> ID %d\n",
                       j, j + 1, ids[j + 1], ids[j]);
            }
        }
        if (!swappedThisPass) {
            printf("    No swaps this pass -- array already sorted!\n");
            break;
        }
    }
    printf("\n  Bubble sort complete: %d pass(es), %d swap(s).\n",
           *passesOut, *swapsOut);
}

void BS_printSorted(const int ids[], const char titles[][MAX_TITLE], int n) {
    printf("\n");
    printf("  +------+------+------------------------------------------+\n");
    printf("  | Rank |  ID  | Title                                    |\n");
    printf("  +------+------+------------------------------------------+\n");
    for (int i = 0; i < n; i++) {
        printf("  | %-4d | %-4d | %-40s |\n", i + 1, ids[i], titles[i]);
    }
    printf("  +------+------+------------------------------------------+\n\n");
}
