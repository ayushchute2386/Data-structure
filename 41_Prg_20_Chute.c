#include <stdio.h>
#include <stdlib.h>

int n, **g, *vis, *st, top;

void dfs(int v) {
    vis[v] = 1;
    for (int i = 0; i < n; i++)
        if (g[v][i] && !vis[i])
            dfs(i);
    st[++top] = v;
}

int main() {
    scanf("%d", &n);
    g = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        g[i] = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++)
            scanf("%d", &g[i][j]);
    }
    vis = calloc(n, sizeof(int));
    st = malloc(n * sizeof(int));
    top = -1;

    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfs(i);

    while (top >= 0) printf("%d ", st[top--]);
    return 0;
}
