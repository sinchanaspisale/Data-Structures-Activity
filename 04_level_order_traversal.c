#include <stdio.h>
#include <stdlib.h>
#define MAX 100

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *createTree(void) {
    int value;
    struct Node *node;
    if (scanf("%d", &value) != 1) return NULL;
    if (value == -1) return NULL;

    node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) exit(1);
    node->data = value;
    node->left = createTree();
    node->right = createTree();
    return node;
}

void levelOrder(struct Node *root) {
    struct Node *queue[MAX];
    int front = 0, rear = 0;

    if (root == NULL) return;
    queue[rear++] = root;

    while (front < rear) {
        struct Node *current = queue[front++];
        printf("%d ", current->data);

        if (current->left != NULL && rear < MAX)
            queue[rear++] = current->left;
        if (current->right != NULL && rear < MAX)
            queue[rear++] = current->right;
    }
}

void freeTree(struct Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    struct Node *root;
    printf("Enter tree in preorder (-1 for NULL):\n");
    root = createTree();
    printf("Level order: ");
    levelOrder(root);
    printf("\n");
    freeTree(root);
    return 0;
}
