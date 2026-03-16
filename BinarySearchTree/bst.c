/*
 * Binary Search Tree (BST) implementation in C
 *
 * Supports:
 *   - insert
 *   - search
 *   - delete
 *   - in-order traversal   (left, root, right) -> sorted order
 *   - pre-order traversal  (root, left, right)
 *   - post-order traversal (left, right, root)
 *   - find min / find max
 *   - height of the tree
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

/* Create a new BST node */
Node *create_node(int data) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->data  = data;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

/* Insert data into the BST; returns the (possibly new) root */
Node *insert(Node *root, int data) {
    if (root == NULL)
        return create_node(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    /* duplicate values are ignored */
    return root;
}

/* Find the node with the minimum value in a subtree */
Node *find_min(Node *root) {
    if (root == NULL)
        return NULL;
    while (root->left != NULL)
        root = root->left;
    return root;
}

/* Find the node with the maximum value in a subtree */
Node *find_max(Node *root) {
    if (root == NULL)
        return NULL;
    while (root->right != NULL)
        root = root->right;
    return root;
}

/* Search for data in the BST; returns the node or NULL */
Node *search(Node *root, int data) {
    if (root == NULL || root->data == data)
        return root;
    if (data < root->data)
        return search(root->left, data);
    return search(root->right, data);
}

/* Delete data from the BST; returns the new root */
Node *delete(Node *root, int data) {
    if (root == NULL)
        return NULL;
    if (data < root->data) {
        root->left = delete(root->left, data);
    } else if (data > root->data) {
        root->right = delete(root->right, data);
    } else {
        /* Node found */
        if (root->left == NULL) {
            Node *tmp = root->right;
            free(root);
            return tmp;
        }
        if (root->right == NULL) {
            Node *tmp = root->left;
            free(root);
            return tmp;
        }
        /* Node has two children: replace with in-order successor */
        Node *successor = find_min(root->right);
        root->data  = successor->data;
        root->right = delete(root->right, successor->data);
    }
    return root;
}

/* In-order traversal: prints nodes in ascending order */
void inorder(Node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

/* Pre-order traversal: root -> left -> right */
void preorder(Node *root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* Post-order traversal: left -> right -> root */
void postorder(Node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

/* Return the height of the tree (0 for a single node, -1 for empty) */
int height(Node *root) {
    if (root == NULL)
        return -1;
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

/* Free all nodes in the BST */
void free_tree(Node *root) {
    if (root == NULL)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;

    int values[] = {5, 3, 7, 1, 4, 6, 8};
    int n = sizeof(values) / sizeof(values[0]);
    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);

    printf("In-order:   ");
    inorder(root);    /* 1 3 4 5 6 7 8 */
    printf("\n");

    printf("Pre-order:  ");
    preorder(root);   /* 5 3 1 4 7 6 8 */
    printf("\n");

    printf("Post-order: ");
    postorder(root);  /* 1 4 3 6 8 7 5 */
    printf("\n");

    printf("Height: %d\n", height(root)); /* 2 */
    printf("Min: %d\n", find_min(root)->data); /* 1 */
    printf("Max: %d\n", find_max(root)->data); /* 8 */

    Node *found = search(root, 4);
    printf("Search 4: %s\n", found ? "found" : "not found");

    root = delete(root, 3);
    printf("After deleting 3, in-order: ");
    inorder(root);    /* 1 4 5 6 7 8 */
    printf("\n");

    free_tree(root);
    return 0;
}
