#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int rightThread;
};

struct Node *newNode(int value) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) exit(1);
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    node->rightThread = 1;
    return node;
}

struct Node *insert(struct Node *root, int value) {
    struct Node *parent = NULL, *current = root;

    while (current != NULL) {
        if (value == current->data) {
            printf("Duplicate key ignored: %d\n", value);
            return root;
        }
        parent = current;
        if (value < current->data) {
            if (current->left == NULL) break;
            current = current->left;
        } else {
            if (current->rightThread) break;
            current = current->right;
        }
    }

    if (parent == NULL) {
        root = newNode(value);
    } else if (value < parent->data) {
        struct Node *node = newNode(value);
        node->left = NULL;
        node->right = parent;
        parent->left = node;
    } else {
        struct Node *node = newNode(value);
        node->right = parent->right;
        parent->right = node;
        parent->rightThread = 0;
    }
    return root;
}

struct Node *leftMost(struct Node *node) {
    if (node == NULL) return NULL;
    while (node->left != NULL)
        node = node->left;
    return node;
}

void inorder(struct Node *root) {
    struct Node *current = leftMost(root);
    while (current != NULL) {
        printf("%d ", current->data);
        if (current->rightThread)
            current = current->right;
        else
            current = leftMost(current->right);
    }
}

void freeTree(struct Node *root) {
    if (root == NULL) return;
    if (!root->rightThread) freeTree(root->right);
    freeTree(root->left);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int n, value, i;

    printf("Enter number of keys: ");
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    printf("Enter keys: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("Inorder traversal: ");
    inorder(root);
    printf("\n");
    freeTree(root);
    return 0;
}
