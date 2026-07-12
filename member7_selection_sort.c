#include "library.h"

void ML_toArray(const MemberList *ml, char names[][MAX_NAME], int *n) {
    *n = 0;
    MemberNode *cur = ml->head;
    while (cur != NULL && *n < ARRAY_MAX) {
        strncpy(names[*n], cur->name, MAX_NAME - 1);
        names[*n][MAX_NAME - 1] = '\0';
        (*n)++;
        cur = cur->next;
    }
}

void SS_selectionSort(char names[][MAX_NAME], int n, int *swapsOut) {
    *swapsOut = 0;
    char tmp[MAX_NAME];

    printf("\n  [SELECTION SORT] Sorting %d member(s) alphabetically...\n\n", n);

    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;

        printf("  -- Pass %d: finding minimum from index %d --\n", i + 1, i);

        for (int j = i + 1; j < n; j++) {
            if (strcmp(names[j], names[minIdx]) < 0) {
                minIdx = j;
                printf("    New minimum: \"%s\" at index %d\n",
                       names[minIdx], minIdx);
            }
        }

        if (minIdx != i) {
            strncpy(tmp,           names[i],      MAX_NAME - 1);
            strncpy(names[i],      names[minIdx], MAX_NAME - 1);
            strncpy(names[minIdx], tmp,           MAX_NAME - 1);
            tmp          [MAX_NAME - 1] = '\0';
            names[i]     [MAX_NAME - 1] = '\0';
            names[minIdx][MAX_NAME - 1] = '\0';

            (*swapsOut)++;
            printf("    Swapped: \"%s\" <-> \"%s\"\n",
                   names[i], names[minIdx]);
        } else {
            printf("    Already in position: \"%s\"\n", names[i]);
        }
    }
    printf("\n  Selection sort complete: %d swap(s) made.\n", *swapsOut);
}

void SS_printSorted(const char names[][MAX_NAME], int n) {
    printf("\n");
    printf("  +------+------------------------------------------+\n");
    printf("  | Rank | Name                                     |\n");
    printf("  +------+------------------------------------------+\n");
    for (int i = 0; i < n; i++) {
        printf("  | %-4d | %-40s |\n", i + 1, names[i]);
    }
    printf("  +------+------------------------------------------+\n\n");
}
