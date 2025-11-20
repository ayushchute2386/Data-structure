#include <stdio.h>
#include <stdlib.h>

int n, timer;
int **g, *vis, *tin, *low;

int dfs(int v, int p) {
    vis[v] = 1;
    tin[v] = low[v] = ++timer;
    int children = 0;
    for (int i = 0; i < n; i++) {
        if (!g[v][i]) continue;
        if (i == p) continue;
        if (vis[i]) {
            if (tin[i] < low[v]) low[v] = tin[i];
        } else {
            dfs(i, v);
            if (low[i] < low[v]) low[v] = low[i];
            if (low[i] >= tin[v] && p != -1) return 1;
            children++;
        }
    }
    if (p == -1 && children > 1) return 1;
    return 0;
}

int main() {
    scanf("%d", &n);
    g = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        g[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) scanf("%d", &g[i][j]);
    }
    vis = calloc(n, sizeof(int));
    tin = malloc(n * sizeof(int));
    low = malloc(n * sizeof(int));
    timer = 0;
    int ans = dfs(0, -1);
    for (int i = 0; i < n; i++) if (!vis[i]) ans = 1;
    if (ans) printf("Not Biconnected");
    else printf("Biconnected");
    return 0;
}
