#include <stdio.h>
#include <stdlib.h>

int graph[100][100];
int visited[100];
int queue[100];
int front = 0, rear = 0;

void bfs(int start, int n) {
    for (int i = 0; i < n; i++) visited[i] = 0;
    queue[rear++] = start;
    visited[start] = 1;
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);
        for (int v = 0; v < n; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
}

void dfsUtil(int u, int n) {
    visited[u] = 1;
    printf("%d ", u);
    for (int v = 0; v < n; v++) {
        if (graph[u][v] && !visited[v]) dfsUtil(v, n);
    }
}

void dfs(int start, int n) {
    for (int i = 0; i < n; i++) visited[i] = 0;
    dfsUtil(start, n);
}

int main() {
    int n = 5;
    graph[0][1] = graph[1][0] = 1;
    graph[0][2] = graph[2][0] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[2][4] = graph[4][2] = 1;

    printf("BFS: ");
    bfs(0, n);

    printf("\nDFS: ");
    dfs(0, n);

    return 0;
}
