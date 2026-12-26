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
        if (value == current->data) return root;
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

int search(struct Node *root, int key) {
    struct Node *current = root;
    while (current != NULL) {
        if (key == current->data) return 1;
        if (key < current->data) {
            current = current->left;
        } else {
            if (current->rightThread) return 0;
            current = current->right;
        }
    }
    return 0;
}

void freeTree(struct Node *root) {
    if (root == NULL) return;
    if (!root->rightThread) freeTree(root->right);
    freeTree(root->left);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int n, value, key, i;

    printf("Enter number of keys: ");
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    printf("Enter keys: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }
    printf("Enter key to search: ");
    scanf("%d", &key);

    if (search(root, key))
        printf("Key %d found in the tree.\n", key);
    else
        printf("Key %d not found in the tree.\n", key);

    freeTree(root);
    return 0;
}
