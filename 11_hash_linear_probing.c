#include <stdio.h>
#define SIZE 10
#define EMPTY -1

int table[SIZE];

void initialize(void) {
    int i;
    for (i = 0; i < SIZE; i++) table[i] = EMPTY;
}

void insert(int key) {
    int index = key % SIZE;
    int start = index;

    while (table[index] != EMPTY) {
        index = (index + 1) % SIZE;
        if (index == start) {
            printf("Hash table is full; %d not inserted\n", key);
            return;
        }
    }
    table[index] = key;
}

int search(int key) {
    int index = key % SIZE;
    int start = index;

    while (table[index] != EMPTY) {
        if (table[index] == key) return index;
        index = (index + 1) % SIZE;
        if (index == start) break;
    }
    return -1;
}

int main(void) {
    int n, key, i, position;

    initialize();
    printf("Enter number of keys (maximum %d): ", SIZE);
    if (scanf("%d", &n) != 1 || n < 0) return 0;

    printf("Enter keys (non-negative integers): ");
    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        if (key < 0) {
            printf("Negative keys are not supported\n");
            continue;
        }
        insert(key);
    }

    printf("Hash table:\n");
    for (i = 0; i < SIZE; i++)
        printf("Index %d: %d\n", i, table[i]);

    printf("Enter key to search: ");
    scanf("%d", &key);
    if (key < 0) {
        printf("Negative keys are not supported\n");
        return 0;
    }
    position = search(key);
    if (position == -1) printf("Key %d not found.\n", key);
    else printf("Key %d found at index %d.\n", key, position);

    return 0;
}
