#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *insert(struct Node *root, int value) {
    if (root == NULL) {
        struct Node *node = (struct Node *)malloc(sizeof(struct Node));
        if (node == NULL) exit(1);
        node->data = value;
        node->left = node->right = NULL;
        return node;
    }
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    return root;
}

struct Node *search(struct Node *root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return search(root->left, key);
    return search(root->right, key);
}

struct Node *minimum(struct Node *root) {
    while (root != NULL && root->left != NULL)
        root = root->left;
    return root;
}

struct Node *deleteNode(struct Node *root, int key) {
    struct Node *temp;
    if (root == NULL) return NULL;

    if (key < root->data) root->left = deleteNode(root->left, key);
    else if (key > root->data) root->right = deleteNode(root->right, key);
    else {
        if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }
        temp = minimum(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

void inorder(struct Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeTree(struct Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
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
    printf("Enter key to search and delete: ");
    scanf("%d", &key);

    if (search(root, key) != NULL) {
        printf("Key %d found.\n", key);
        root = deleteNode(root, key);
        printf("Inorder after deletion: ");
        inorder(root);
        printf("\n");
    } else {
        printf("Key %d not found; tree unchanged.\n", key);
    }

    freeTree(root);
    return 0;
}
