/*
 * Singly Linked List implementation in C
 *
 * Supports:
 *   - Insert at head
 *   - Insert at tail
 *   - Insert at a given position
 *   - Delete by value
 *   - Search by value
 *   - Print the list
 *   - Get the length
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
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
    node->next = NULL;
    return node;
}

/* Insert a node at the head of the list */
void insert_head(Node **head, int data) {
    Node *node = create_node(data);
    node->next = *head;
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
}

/* Insert a node at position pos (0-indexed); appends if pos >= length */
void insert_at(Node **head, int data, int pos) {
    if (pos <= 0) {
        insert_head(head, data);
        return;
    }
    Node *cur = *head;
    for (int i = 0; i < pos - 1 && cur->next != NULL; i++)
        cur = cur->next;
    Node *node = create_node(data);
    node->next = cur->next;
    cur->next = node;
}

/* Delete the first node with the given value; returns 1 on success, 0 if not found */
int delete_value(Node **head, int data) {
    if (*head == NULL)
        return 0;
    if ((*head)->data == data) {
        Node *tmp = *head;
        *head = (*head)->next;
        free(tmp);
        return 1;
    }
    Node *cur = *head;
    while (cur->next != NULL && cur->next->data != data)
        cur = cur->next;
    if (cur->next == NULL)
        return 0;
    Node *tmp = cur->next;
    cur->next = tmp->next;
    free(tmp);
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

/* Print all nodes in the list */
void print_list(Node *head) {
    while (head != NULL) {
        printf("%d", head->data);
        if (head->next != NULL)
            printf(" -> ");
        head = head->next;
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
    insert_at(&head, 10, 2);

    printf("List: ");
    print_list(head);                     /* 0 -> 1 -> 10 -> 2 -> 3 */
    printf("Length: %d\n", length(head)); /* 5 */

    delete_value(&head, 10);
    printf("After deleting 10: ");
    print_list(head);                     /* 0 -> 1 -> 2 -> 3 */

    Node *found = search(head, 2);
    printf("Search 2: %s\n", found ? "found" : "not found");

    free_list(&head);
    return 0;
}
