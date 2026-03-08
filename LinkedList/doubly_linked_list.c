/*
 * Doubly Linked List implementation in C
 *
 * Supports:
 *   - Insert at head
 *   - Insert at tail
 *   - Delete by value
 *   - Search by value
 *   - Print forward and backward
 *   - Get the length
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

/* Create a new node with the given data */
Node *create_node(int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

/* Insert a node at the head of the list */
void insert_head(Node **head, int data) {
    Node *node = create_node(data);
    node->next = *head;
    if (*head != NULL)
        (*head)->prev = node;
    *head = node;
}

/* Insert a node at the tail of the list */
void insert_tail(Node **head, int data) {
    Node *node = create_node(data);
    if (*head == NULL) {
        *head = node;
        return;
    }
    Node *cur = *head;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = node;
    node->prev = cur;
}

/* Delete the first node with the given value; returns 1 on success, 0 if not found */
int delete_value(Node **head, int data) {
    Node *cur = *head;
    while (cur != NULL && cur->data != data)
        cur = cur->next;
    if (cur == NULL)
        return 0;
    if (cur->prev != NULL)
        cur->prev->next = cur->next;
    else
        *head = cur->next;
    if (cur->next != NULL)
        cur->next->prev = cur->prev;
    free(cur);
    return 1;
}

/* Search for a value; returns the node pointer or NULL if not found */
Node *search(Node *head, int data) {
    while (head != NULL) {
        if (head->data == data)
            return head;
        head = head->next;
    }
    return NULL;
}

/* Return the number of nodes in the list */
int length(Node *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

/* Print all nodes forward */
void print_forward(Node *head) {
    while (head != NULL) {
        printf("%d", head->data);
        if (head->next != NULL)
            printf(" <-> ");
        head = head->next;
    }
    printf("\n");
}

/* Print all nodes backward starting from the tail */
void print_backward(Node *head) {
    if (head == NULL) {
        printf("\n");
        return;
    }
    while (head->next != NULL)
        head = head->next;
    while (head != NULL) {
        printf("%d", head->data);
        if (head->prev != NULL)
            printf(" <-> ");
        head = head->prev;
    }
    printf("\n");
}

/* Free all nodes in the list */
void free_list(Node **head) {
    Node *cur = *head;
    while (cur != NULL) {
        Node *tmp = cur;
        cur = cur->next;
        free(tmp);
    }
    *head = NULL;
}

int main(void) {
    Node *head = NULL;

    insert_tail(&head, 1);
    insert_tail(&head, 2);
    insert_tail(&head, 3);
    insert_head(&head, 0);

    printf("Forward:  ");
    print_forward(head);   /* 0 <-> 1 <-> 2 <-> 3 */
    printf("Backward: ");
    print_backward(head);  /* 3 <-> 2 <-> 1 <-> 0 */
    printf("Length: %d\n", length(head)); /* 4 */

    delete_value(&head, 2);
    printf("After deleting 2: ");
    print_forward(head);   /* 0 <-> 1 <-> 3 */

    Node *found = search(head, 3);
    printf("Search 3: %s\n", found ? "found" : "not found");

    free_list(&head);
    return 0;
}
