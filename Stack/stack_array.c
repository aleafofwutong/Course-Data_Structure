/*
 * Stack implementation in C (array-based)
 *
 * Supports:
 *   - push
 *   - pop
 *   - peek (top element without removing)
 *   - is_empty
 *   - is_full
 *   - print
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

/* Initialize the stack */
void init(Stack *s) {
    s->top = -1;
}

/* Return 1 if the stack is empty, 0 otherwise */
int is_empty(const Stack *s) {
    return s->top == -1;
}

/* Return 1 if the stack is full, 0 otherwise */
int is_full(const Stack *s) {
    return s->top == MAX_SIZE - 1;
}

/* Push an element onto the stack; returns 1 on success, 0 if full */
int push(Stack *s, int data) {
    if (is_full(s)) {
        fprintf(stderr, "Stack overflow\n");
        return 0;
    }
    s->data[++(s->top)] = data;
    return 1;
}

/* Pop and return the top element; exits on underflow */
int pop(Stack *s) {
    if (is_empty(s)) {
        fprintf(stderr, "Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return s->data[(s->top)--];
}

/* Return the top element without removing it; exits on empty stack */
int peek(const Stack *s) {
    if (is_empty(s)) {
        fprintf(stderr, "Stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return s->data[s->top];
}

/* Print all elements from top to bottom */
void print_stack(const Stack *s) {
    if (is_empty(s)) {
        printf("(empty)\n");
        return;
    }
    printf("top -> ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d", s->data[i]);
        if (i > 0)
            printf(" -> ");
    }
    printf("\n");
}

int main(void) {
    Stack s;
    init(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);

    printf("Stack: ");
    print_stack(&s);      /* top -> 30 -> 20 -> 10 */

    printf("Peek: %d\n", peek(&s)); /* 30 */

    printf("Pop: %d\n", pop(&s));   /* 30 */
    printf("Pop: %d\n", pop(&s));   /* 20 */

    printf("Stack after pops: ");
    print_stack(&s);      /* top -> 10 */

    return 0;
}
