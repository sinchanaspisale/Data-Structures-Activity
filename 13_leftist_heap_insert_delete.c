#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key, npl;
    struct Node *left, *right;
};

int getNPL(struct Node *node) {
    return node == NULL ? -1 : node->npl;
}

struct Node *merge(struct Node *a, struct Node *b) {
    struct Node *temp;
    if (a == NULL) return b;
    if (b == NULL) return a;

    if (a->key > b->key) {
        temp = a;
        a = b;
        b = temp;
    }

    a->right = merge(a->right, b);
    if (getNPL(a->left) < getNPL(a->right)) {
        temp = a->left;
        a->left = a->right;
        a->right = temp;
    }
    a->npl = getNPL(a->right) + 1;
    return a;
}

struct Node *insert(struct Node *root, int key) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) exit(1);
    node->key = key;
    node->npl = 0;
    node->left = node->right = NULL;
    return merge(root, node);
}

struct Node *deleteMin(struct Node *root, int *minimum) {
    struct Node *newRoot;
    if (root == NULL) return NULL;
    *minimum = root->key;
    newRoot = merge(root->left, root->right);
    free(root);
    return newRoot;
}

void freeHeap(struct Node *root) {
    if (root == NULL) return;
    freeHeap(root->left);
    freeHeap(root->right);
    free(root);
}

int main(void) {
    struct Node *root = NULL;
    int n, key, i, minimum;

    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    printf("Enter elements: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        root = insert(root, key);
    }

    if (root == NULL) {
        printf("Heap is empty\n");
        return 0;
    }

    printf("Minimum element: %d\n", root->key);
    root = deleteMin(root, &minimum);
    printf("Deleted minimum: %d\n", minimum);
    if (root != NULL) printf("Minimum element after deletion: %d\n", root->key);
    else printf("Heap is empty after deletion\n");

    freeHeap(root);
    return 0;
}
