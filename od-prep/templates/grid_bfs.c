/* 网格 BFS / 拓扑排序母题模板
 * grid 约定：0 可走、1 障碍；返回从 (0,0) 到 (rows-1,cols-1) 最短步数，-1 不可达。
 * 用 od_util 的 iqueue，避免现场手写环形队列。 */
#include "od_util.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int grid_shortest(const int *grid, int rows, int cols)
{
    if (!grid || rows <= 0 || cols <= 0) return -1;
    int total = rows * cols;
    if (grid[0] == 1 || grid[total - 1] == 1) return -1;
    int *dist = (int*)malloc((size_t)total * sizeof(int));
    for (int i = 0; i < total; ++i) dist[i] = -1;
    iqueue q; iqueue_init(&q, total + 1);
    dist[0] = 0; iqueue_push(&q, 0);
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    while (!iqueue_empty(&q)) {
        int cur = iqueue_pop(&q);
        int r = cur / cols, c = cur % cols;
        if (r == rows - 1 && c == cols - 1) {
            int ans = dist[cur];              /* 先取值再释放，避免 use-after-free */
            iqueue_free(&q); free(dist);
            return ans;
        }
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            int ni = nr * cols + nc;
            if (grid[ni] == 1 || dist[ni] != -1) continue;
            dist[ni] = dist[cur] + 1;
            iqueue_push(&q, ni);
        }
    }
    iqueue_free(&q); free(dist);
    return -1;
}

/* 拓扑排序：返回是否存在合法顺序（无环）。indeg 会被修改，调用前自行复制。 */
int topo_ok(int *indeg, int *const *adj, const int *adj_len, int n)
{
    iqueue q; iqueue_init(&q, n + 1);
    for (int i = 0; i < n; ++i) if (indeg[i] == 0) iqueue_push(&q, i);
    int visited = 0;
    while (!iqueue_empty(&q)) {
        int u = iqueue_pop(&q); ++visited;
        for (int j = 0; j < adj_len[u]; ++j) {
            int v = adj[u][j];
            if (--indeg[v] == 0) iqueue_push(&q, v);
        }
    }
    iqueue_free(&q);
    return visited == n;   /* 有环则 visited < n */
}

int main(void)
{
    int g[] = {0,0,0,
               1,1,0,
               0,0,0};
    assert(grid_shortest(g, 3, 3) == 4);
    int g2[] = {0,1,
                1,0};
    assert(grid_shortest(g2, 2, 2) == -1);
    assert(grid_shortest(NULL, 0, 0) == -1);
    int g3[] = {0};
    assert(grid_shortest(g3, 1, 1) == 0);

    int indeg[] = {0, 1, 1, 2};
    int e0[] = {1,2}, e1[] = {3}, e2[] = {3};
    int *adj[] = {e0, e1, e2, NULL};
    int alen[] = {2, 1, 1, 0};
    assert(topo_ok(indeg, adj, alen, 4) == 1);
    int cyc[] = {1, 1, 0};
    int c0[] = {1}, c1[] = {0};
    int *adj2[] = {c0, c1, NULL};
    int alen2[] = {1, 1, 0};
    assert(topo_ok(cyc, adj2, alen2, 3) == 0);
    printf("grid_bfs: all tests passed\n");
    return 0;
}
