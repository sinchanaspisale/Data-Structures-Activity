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

struct Node *deleteMin(struct Node *root) {
    struct Node *newRoot;
    if (root == NULL) return NULL;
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
    struct Node *heap1 = NULL, *heap2 = NULL, *merged;
    int n1, n2, key, i;

    printf("Enter number of elements in heap 1: ");
    if (scanf("%d", &n1) != 1 || n1 < 0) return 0;
    printf("Enter heap 1 elements: ");
    for (i = 0; i < n1; i++) {
        scanf("%d", &key);
        heap1 = insert(heap1, key);
    }

    printf("Enter number of elements in heap 2: ");
    if (scanf("%d", &n2) != 1 || n2 < 0) {
        freeHeap(heap1);
        return 0;
    }
    printf("Enter heap 2 elements: ");
    for (i = 0; i < n2; i++) {
        scanf("%d", &key);
        heap2 = insert(heap2, key);
    }

    merged = merge(heap1, heap2);
    printf("Merged heap elements in ascending order: ");
    while (merged != NULL) {
        printf("%d ", merged->key);
        merged = deleteMin(merged);
    }
    printf("\n");
    return 0;
}
