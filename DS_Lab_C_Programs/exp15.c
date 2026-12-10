#include<stdio.h>
#define M 50
int a[M][M];
int vis[M];
int V;
int rd(char *msg)
{
    int x = 0;
    printf("%s", msg);
    scanf("%d", &x);
    return x;
}
void dfs(int u)
{
    int i;
    vis[u] = 1;
    printf("%d ", u);
    for (i = 0; i < V; i++)
    {
        if (a[u][i] && !vis[i])
            dfs(i);
    }
}
void dfsi(int s)
{
    int st[M * M], top = 0, u, i;
    st[top++] = s;
    while (top > 0)
    {
        u = st[--top];
        if (vis[u])
            continue;
        vis[u] = 1;
        printf("%d ", u);
        for (i = V - 1; i >= 0; i--)
        {
            if (a[u][i] && !vis[i])
                st[top++] = i;
        }
    }
}
void bfs(int s)
{
    int q[M], front = 0, rear = 0, u, i;
    vis[s] = 1;
    q[rear++] = s;
    while (front < rear)
    {
        u = q[front++];
        printf("%d ", u);
        for (i = 0; i < V; i++)
        {
            if (a[u][i] && !vis[i])
            {
                vis[i] = 1;
                q[rear++] = i;
            }
        }
    }
}
void topo()
{
    int indeg[M] = {0}, q[M], front = 0, rear = 0, i, j, u;
    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            indeg[j] = indeg[j] + a[i][j];
    for (i = 0; i < V; i++)
    {
        if (indeg[i] == 0)
            q[rear++] = i;
    }
    while (front < rear)
    {
        u = q[front++];
        for (j = 0; j < V; j++)
        {
            if (a[u][j])
            {
                indeg[j]--;
                if (indeg[j] == 0)
                    q[rear++] = j;
            }
        }
    }
    if (rear < V)
    {
        printf("Graph has a cycle: no topological ordering\n");
        return;
    }
    printf("Topological order: ");
    for (i = 0; i < V; i++)
        printf("%d ", q[i]);
    printf("\n");
}
int main()
{
    int c, s, i, j;
    V = rd("Number of vertices: ");
    if (V < 1 || V > M)
    {
        printf("Invalid number\n");
        return 1;
    }
    printf("Enter adjacency matrix (row i, column j = 1 if edge i->j):\n");
    for (i = 0; i < V; i++)
        for (j = 0; j < V; j++)
            a[i][j] = (rd("") != 0);
    for (;;)
    {
        printf("\n1.DFS(Recursive) 2.DFS(Iterative) 3.BFS 4.Topological Sort 5.Traverse all vertices 0.Exit\n");
        c = rd("Choice: ");
        if (c >= 1 && c <= 3)
        {
            s = rd("Start vertex: ");
            if (s < 0 || s >= V)
            {
                printf("Invalid vertex\n");
                continue;
            }
        }
        for (i = 0; i < M; i++)
            vis[i] = 0;
        switch (c)
        {
        case 1:
            printf("Recursive DFS: ");
            dfs(s);
            printf("\n");
            break;
        case 2:
            printf("Iterative DFS: ");
            dfsi(s);
            printf("\n");
            break;
        case 3:
            printf("BFS: ");
            bfs(s);
            printf("\n");
            break;
        case 4:
            topo();
            break;
        case 5:
            printf("DFS: ");
            for (i = 0; i < V; i++)
            {
                if (!vis[i])
                    dfs(i);
            }
            for (i = 0; i < M; i++)
                vis[i] = 0;
            printf("\nBFS: ");
            for (i = 0; i < V; i++)
            {
                if (!vis[i])
                    bfs(i);
            }
            printf("\n");
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
