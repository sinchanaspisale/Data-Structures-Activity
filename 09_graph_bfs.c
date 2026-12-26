#include <stdio.h>
#define MAX 50

int main(void) {
    int graph[MAX][MAX], visited[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    int n, start, i, j, vertex;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) return 0;

    printf("Enter adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    printf("Enter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);
    if (start < 0 || start >= n) {
        printf("Invalid starting vertex\n");
        return 0;
    }

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS traversal: ");
    while (front < rear) {
        vertex = queue[front++];
        printf("%d ", vertex);

        for (i = 0; i < n; i++) {
            if (graph[vertex][i] != 0 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
    return 0;
}
