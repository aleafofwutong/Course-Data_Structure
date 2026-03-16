/*
 * Queue implementation in C (array-based, circular buffer)
 *
 * Supports:
 *   - enqueue
 *   - dequeue
 *   - front (peek without removing)
 *   - is_empty
 *   - is_full
 *   - size
 *   - print
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int head;
    int tail;
    int count;
} Queue;

/* Initialize the queue */
void init(Queue *q) {
    q->head  = 0;
    q->tail  = 0;
    q->count = 0;
}

/* Return 1 if the queue is empty, 0 otherwise */
int is_empty(const Queue *q) {
    return q->count == 0;
}

/* Return 1 if the queue is full, 0 otherwise */
int is_full(const Queue *q) {
    return q->count == MAX_SIZE;
}

/* Return the number of elements currently in the queue */
int size(const Queue *q) {
    return q->count;
}

/* Enqueue an element; returns 1 on success, 0 if full */
int enqueue(Queue *q, int data) {
    if (is_full(q)) {
        fprintf(stderr, "Queue overflow\n");
        return 0;
    }
    q->data[q->tail] = data;
    q->tail = (q->tail + 1) % MAX_SIZE;
    q->count++;
    return 1;
}

/* Dequeue and return the front element; exits on underflow */
int dequeue(Queue *q) {
    if (is_empty(q)) {
        fprintf(stderr, "Queue underflow\n");
        exit(EXIT_FAILURE);
    }
    int val = q->data[q->head];
    q->head = (q->head + 1) % MAX_SIZE;
    q->count--;
    return val;
}

/* Return the front element without removing it; exits on empty queue */
int front(const Queue *q) {
    if (is_empty(q)) {
        fprintf(stderr, "Queue is empty\n");
        exit(EXIT_FAILURE);
    }
    return q->data[q->head];
}

/* Print all elements from front to back */
void print_queue(const Queue *q) {
    if (is_empty(q)) {
        printf("(empty)\n");
        return;
    }
    printf("front -> ");
    for (int i = 0; i < q->count; i++) {
        printf("%d", q->data[(q->head + i) % MAX_SIZE]);
        if (i < q->count - 1)
            printf(" -> ");
    }
    printf(" <- back\n");
}

int main(void) {
    Queue q;
    init(&q);

    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);

    printf("Queue: ");
    print_queue(&q);            /* front -> 10 -> 20 -> 30 <- back */

    printf("Front: %d\n", front(&q));     /* 10 */
    printf("Dequeue: %d\n", dequeue(&q)); /* 10 */
    printf("Dequeue: %d\n", dequeue(&q)); /* 20 */

    printf("Queue after dequeues: ");
    print_queue(&q);            /* front -> 30 <- back */
    printf("Size: %d\n", size(&q)); /* 1 */

    return 0;
}
