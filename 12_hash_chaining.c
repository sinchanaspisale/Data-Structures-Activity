#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

struct Node {
    int key;
    struct Node *next;
};

struct Node *table[SIZE] = {NULL};

void insert(int key) {
    int index = key % SIZE;
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) exit(1);
    node->key = key;
    node->next = table[index];
    table[index] = node;
}

int search(int key) {
    int index = key % SIZE;
    struct Node *current = table[index];
    while (current != NULL) {
        if (current->key == key) return index;
        current = current->next;
    }
    return -1;
}

void display(void) {
    int i;
    for (i = 0; i < SIZE; i++) {
        struct Node *current = table[i];
        printf("%d: ", i);
        if (current == NULL) printf("empty");
        while (current != NULL) {
            printf("%d", current->key);
            current = current->next;
            if (current != NULL) printf(" -> ");
        }
        printf("\n");
    }
}

void freeTable(void) {
    int i;
    for (i = 0; i < SIZE; i++) {
        struct Node *current = table[i];
        while (current != NULL) {
            struct Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
}

int main(void) {
    int n, key, i, position;

    printf("Enter number of keys: ");
    if (scanf("%d", &n) != 1 || n < 0) return 0;
    printf("Enter non-negative keys: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        if (key >= 0) insert(key);
        else printf("Negative key ignored\n");
    }

    printf("Hash table:\n");
    display();

    printf("Enter key to search: ");
    scanf("%d", &key);
    if (key < 0) {
        printf("Negative keys are not supported\n");
    } else {
        position = search(key);
        if (position == -1) printf("Key %d not found.\n", key);
        else printf("Key %d found at index %d.\n", key, position);
    }

    freeTable();
    return 0;
}
