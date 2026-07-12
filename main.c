#include "library.h"

static void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void pausePrompt(void) {
    printf("\n  Press ENTER to continue...");

    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

static void readLine(char *buf, int maxLen) {
    if (fgets(buf, maxLen, stdin)) {
        int len = (int)strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

static void printBanner(void) {
    printf("|      LIBRARY MANAGEMENT SYSTEM         |\n");
}

static void printMainMenu(const BookList *bl, const MemberList *ml,
                          const WaitQueue *wq, const ReturnStack *rs) {
    printBanner();
    printf("\n");
    printf("  Stats:  Books = %d   Members = %d   Queue = %d   Returns = %d\n",
           BL_getSize(bl), ML_getSize(ml), wq->size, rs->top + 1);
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |               MAIN MENU                   |\n");
    printf("  +-------------------------------------------+\n");
    printf("  |  [1]  Add Book          (Singly LL)       |\n");
    printf("  |  [2]  Add Member        (Doubly LL)       |\n");
    printf("  |  [3]  Waiting Queue     (Queue / FIFO)    |\n");
    printf("  |  [4]  Return Pile       (Stack / LIFO)    |\n");
    printf("  |  [5]  Search Book       (Linear Search)   |\n");
    printf("  |  [6]  Sort Books        (Bubble Sort)     |\n");
    printf("  |  [7]  Sort Members      (Selection Sort)  |\n");
    printf("  |  [8]  View All Books                      |\n");
    printf("  |  [9]  View All Members                    |\n");
    printf("  |  [0]  Exit                                |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n  Enter choice: ");
}

static void menuAddBook(BookList *bl) {
    clearScreen();
    printf("  == MEMBER 1: ADD BOOK (Singly Linked List) ==\n\n");
    printf("  Enter Book ID   : ");
    char buf[32];
    readLine(buf, sizeof(buf));
    int id = atoi(buf);
    if (id <= 0) {
        printf("  Invalid ID. Must be a positive number.\n");
        pausePrompt();
        return;
    }
    printf("  Enter Book Title: ");
    char title[MAX_TITLE];
    readLine(title, sizeof(title));
    if (strlen(title) == 0) {
        printf("  Title cannot be empty.\n");
        pausePrompt();
        return;
    }
    BL_addBook(bl, id, title);
    pausePrompt();
}

static void menuAddMember(MemberList *ml) {
    clearScreen();
    printf("  == MEMBER 2: ADD MEMBER (Doubly Linked List) ==\n\n");
    printf("  Enter Member ID  : ");
    char buf[32];
    readLine(buf, sizeof(buf));
    int id = atoi(buf);
    if (id <= 0) {
        printf("  Invalid ID. Must be a positive number.\n");
        pausePrompt();
        return;
    }
    printf("  Enter Member Name: ");
    char name[MAX_NAME];
    readLine(name, sizeof(name));
    if (strlen(name) == 0) {
        printf("  Name cannot be empty.\n");
        pausePrompt();
        return;
    }
    ML_addMember(ml, id, name);
    pausePrompt();
}

static void menuQueue(WaitQueue *wq) {
    char c[8];
    while (1) {
        clearScreen();
        printf("  == MEMBER 3: WAITING QUEUE (FIFO) ==\n\n");
        Q_display(wq);
        printf("  [1]  Enqueue -- add student to waiting line\n");
        printf("  [2]  Dequeue -- serve the front student\n");
        printf("  [3]  Peek    -- view front without removing\n");
        printf("  [0]  Back to main menu\n");
        printf("\n  Choice: ");
        readLine(c, sizeof(c));

        if (c[0] == '0') break;
        else if (c[0] == '1') {
            printf("  Student Name : ");
            char sn[MAX_NAME];
            readLine(sn, sizeof(sn));
            printf("  Book Title   : ");
            char bt[MAX_TITLE];
            readLine(bt, sizeof(bt));
            Q_enqueue(wq, sn, bt);
        } else if (c[0] == '2') {
            Q_dequeue(wq);
        } else if (c[0] == '3') {
            Q_peek(wq);
        }
        pausePrompt();
    }
}

static void menuStack(ReturnStack *rs) {
    char c[8];
    while (1) {
        clearScreen();
        printf("  == MEMBER 4: RETURN PILE (LIFO STACK) ==\n\n");
        ST_display(rs);
        printf("  [1]  Push  -- add a returned book to the pile\n");
        printf("  [2]  Pop   -- take the top book from the pile\n");
        printf("  [3]  Peek  -- view top without removing\n");
        printf("  [0]  Back to main menu\n");
        printf("\n  Choice: ");
        readLine(c, sizeof(c));

        if (c[0] == '0') break;
        else if (c[0] == '1') {
            printf("  Book Title   : ");
            char bt[MAX_TITLE];
            readLine(bt, sizeof(bt));
            printf("  Returned By  : ");
            char by[MAX_NAME];
            readLine(by, sizeof(by));
            ST_push(rs, bt, by);
        } else if (c[0] == '2') {
            ST_pop(rs);
        } else if (c[0] == '3') {
            ST_peek(rs);
        }
        pausePrompt();
    }
}

static void menuSearch(const BookList *bl) {
    clearScreen();
    printf("  == MEMBER 5: SEARCH BOOK (Array + Linear Search) ==\n\n");
    if (BL_getSize(bl) == 0) {
        printf("  No books in library yet. Please add books first.\n");
        pausePrompt();
        return;
    }
    int  ids   [ARRAY_MAX];
    char titles[ARRAY_MAX][MAX_TITLE];
    int  n = 0;
    BL_toArray(bl, ids, titles, &n);

    printf("  Enter search keyword: ");
    char query[MAX_TITLE];
    readLine(query, sizeof(query));
    if (strlen(query) == 0) {
        printf("  Search keyword cannot be empty.\n");
        pausePrompt();
        return;
    }
    int steps;
    int result = LS_linearSearch(
                     (const char (*)[MAX_TITLE])titles, n, query, &steps);
    if (result >= 0)
        printf("  RESULT: \"%s\" (ID: %d) found at index %d.\n",
               titles[result], ids[result], result);
    else
        printf("  RESULT: No book matching \"%s\" was found.\n", query);
    pausePrompt();
}

static void menuBubbleSort(const BookList *bl) {
    clearScreen();
    printf("  == MEMBER 6: SORT BOOKS BY ID (Bubble Sort) ==\n\n");
    if (BL_getSize(bl) < 2) {
        printf("  Need at least 2 books to sort.\n");
        pausePrompt();
        return;
    }
    int  ids   [ARRAY_MAX];
    char titles[ARRAY_MAX][MAX_TITLE];
    int  n = 0;
    BL_toArray(bl, ids, titles, &n);

    printf("  Before sorting:\n");
    BS_printSorted(ids, (const char (*)[MAX_TITLE])titles, n);

    int swaps, passes;
    BS_bubbleSort(ids, titles, n, &swaps, &passes);

    printf("\n  After sorting:\n");
    BS_printSorted(ids, (const char (*)[MAX_TITLE])titles, n);
    pausePrompt();
}

static void menuSelectionSort(const MemberList *ml) {
    clearScreen();
    printf("  == MEMBER 7: SORT MEMBERS A-Z (Selection Sort) ==\n\n");
    if (ML_getSize(ml) < 2) {
        printf("  Need at least 2 members to sort.\n");
        pausePrompt();
        return;
    }
    char names[ARRAY_MAX][MAX_NAME];
    int  n = 0;
    ML_toArray(ml, names, &n);

    printf("  Before sorting:\n");
    SS_printSorted((const char (*)[MAX_NAME])names, n);

    int swaps;
    SS_selectionSort(names, n, &swaps);

    printf("\n  After sorting:\n");
    SS_printSorted((const char (*)[MAX_NAME])names, n);
    pausePrompt();
}

int main(void) {
    BookList    bl;
    MemberList  ml;
    WaitQueue   wq;
    ReturnStack rs;

    BL_init(&bl);
    ML_init(&ml);
    Q_init (&wq);
    ST_init(&rs);

    printf("  Loading sample data...\n\n");
    BL_addBook(&bl, 103, "Yuganthaya");
    BL_addBook(&bl, 101, "AMBA YAHALUWO");
    BL_addBook(&bl, 107, "Gamperaliya");
    BL_addBook(&bl, 102, "Madol Doova");
    BL_addBook(&bl, 105, "Kaliyugaya");
    printf("\n");

    ML_addMember(&ml, 1, "Amara Perera");
    ML_addMember(&ml, 2, "Sahan Fernando");
    ML_addMember(&ml, 3, "Nimali De Silva");
    ML_addMember(&ml, 4, "Ruwan Jayawardena");
    ML_addMember(&ml, 5, "Fathima Nizar");
    printf("\n");

    Q_enqueue(&wq, "Sahan Fernando",  "AMBA YAHALUWO");
    Q_enqueue(&wq, "Nimali De Silva", "Yuganthaya");
    printf("\n");

    ST_push(&rs, "Madol Doova", "Amara Perera");
    ST_push(&rs, "Kaliyugaya", "Ruwan Jayawardena");
    printf("\n");

    printf("  Sample data loaded successfully!\n");
    pausePrompt();

    char choice[8];
    while (1) {
        clearScreen();
        printMainMenu(&bl, &ml, &wq, &rs);
        readLine(choice, sizeof(choice));

        switch (choice[0]) {
            case '1': menuAddBook      (&bl);        break;
            case '2': menuAddMember    (&ml);        break;
            case '3': menuQueue        (&wq);        break;
            case '4': menuStack        (&rs);        break;
            case '5': menuSearch       (&bl);        break;
            case '6': menuBubbleSort   (&bl);        break;
            case '7': menuSelectionSort(&ml);        break;
            case '8':
                clearScreen();
                printf("  == ALL BOOKS (Singly Linked List) ==\n");
                BL_display(&bl);
                pausePrompt();
                break;
            case '9':
                clearScreen();
                printf("  == ALL MEMBERS (Doubly Linked List) ==\n");
                ML_display(&ml);
                pausePrompt();
                break;
            case '0':
                printf("\n  Freeing memory...\n");
                BL_free(&bl);
                ML_free(&ml);
                printf("  Goodbye!\n\n");
                return 0;
            default:
                printf("\n  Invalid choice. Please enter 0-9.\n");
                pausePrompt();
        }
    }
}
