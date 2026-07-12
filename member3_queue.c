#include "library.h"

void Q_init(WaitQueue *q) {
    q->front = 0;
    q->rear  = 0;
    q->size  = 0;
}

int Q_isEmpty(const WaitQueue *q) { return q->size == 0; }
int Q_isFull (const WaitQueue *q) { return q->size == QUEUE_MAX; }

void Q_enqueue(WaitQueue *q, const char *student, const char *book) {
    if (Q_isFull(q)) {
        printf("  [QUEUE] Queue is full! Cannot add more students.\n");
        return;
    }
    strncpy(q->items[q->rear].studentName, student, MAX_NAME  - 1);
    q->items[q->rear].studentName[MAX_NAME  - 1] = '\0';
    strncpy(q->items[q->rear].bookTitle,   book,    MAX_TITLE - 1);
    q->items[q->rear].bookTitle  [MAX_TITLE - 1] = '\0';

    q->rear = (q->rear + 1) % QUEUE_MAX;
    q->size++;
    printf("  [QUEUE] Enqueued: \"%s\" waiting for \"%s\" | Queue size: %d\n",
           student, book, q->size);
}

QueueItem Q_dequeue(WaitQueue *q) {
    QueueItem empty;
    memset(&empty, 0, sizeof(QueueItem));
    if (Q_isEmpty(q)) {
        printf("  [QUEUE] Queue is empty! No one to serve.\n");
        return empty;
    }
    QueueItem served = q->items[q->front];
    q->front = (q->front + 1) % QUEUE_MAX;
    q->size--;
    printf("  [QUEUE] Served (dequeued): \"%s\" gets \"%s\" | Remaining: %d\n",
           served.studentName, served.bookTitle, q->size);
    return served;
}

QueueItem Q_peek(const WaitQueue *q) {
    QueueItem empty;
    memset(&empty, 0, sizeof(QueueItem));
    if (Q_isEmpty(q)) {
        printf("  [QUEUE] Queue is empty.\n");
        return empty;
    }
    printf("  [QUEUE] Front: \"%s\" waiting for \"%s\"\n",
           q->items[q->front].studentName,
           q->items[q->front].bookTitle);
    return q->items[q->front];
}

void Q_display(const WaitQueue *q) {
    if (Q_isEmpty(q)) {
        printf("  [QUEUE] Waiting queue is empty.\n");
        return;
    }
    printf("\n  Queue (FRONT --> REAR):\n");
    printf("  +----------+---------------------------+----------------------------+\n");
    printf("  | Position | Student Name              | Book Requested             |\n");
    printf("  +----------+---------------------------+----------------------------+\n");
    for (int i = 0; i < q->size; i++) {
        int idx = (q->front + i) % QUEUE_MAX;
        char pos_label[12];
        if (i == 0)
            snprintf(pos_label, sizeof(pos_label), "FRONT");
        else if (i == q->size - 1)
            snprintf(pos_label, sizeof(pos_label), "REAR");
        else
            snprintf(pos_label, sizeof(pos_label), "%d", i + 1);

        printf("  | %-8s | %-25s | %-26s |\n",
               pos_label,
               q->items[idx].studentName,
               q->items[idx].bookTitle);
    }
    printf("  +----------+---------------------------+----------------------------+\n");
    printf("  Total in queue: %d\n\n", q->size);
}
