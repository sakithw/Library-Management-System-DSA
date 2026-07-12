#include "library.h"

static int containsIgnoreCase(const char *haystack, const char *needle) {
    char h[MAX_TITLE], n[MAX_TITLE];
    int i;
    for (i = 0; haystack[i] && i < MAX_TITLE - 1; i++)
        h[i] = (haystack[i] >= 'A' && haystack[i] <= 'Z')
               ? (char)(haystack[i] + 32) : haystack[i];
    h[i] = '\0';
    for (i = 0; needle[i] && i < MAX_TITLE - 1; i++)
        n[i] = (needle[i] >= 'A' && needle[i] <= 'Z')
               ? (char)(needle[i] + 32) : needle[i];
    n[i] = '\0';
    return strstr(h, n) != NULL;
}

int LS_linearSearch(const char titles[][MAX_TITLE], int n,
                    const char *query, int *stepsOut) {
    *stepsOut = 0;

    printf("\n  [LINEAR SEARCH] Keyword: \"%s\"\n", query);
    printf("  Scanning %d book(s)...\n", n);
    printf("\n");
    printf("  +-------+------------------------------------------+--------+\n");
    printf("  | Index | Title                                    | Match? |\n");
    printf("  +-------+------------------------------------------+--------+\n");

    for (int i = 0; i < n; i++) {
        (*stepsOut)++;
        int found = containsIgnoreCase(titles[i], query);
        printf("  | [%3d] | %-40s | %-6s |\n",
               i, titles[i], found ? "YES <<" : "no");
        if (found) {
            printf("  +-------+------------------------------------------+--------+\n");
            printf("  FOUND at index %d after %d comparison(s).\n\n",
                   i, *stepsOut);
            return i;
        }
    }
    printf("  +-------+------------------------------------------+--------+\n");
    printf("  NOT FOUND. Scanned all %d item(s).\n\n", n);
    return -1;
}
