#include<stdio.h>
#define M 100
int a[M][M];
int lab[M];
int vis[M];
int n;
int rd(char *msg)
{
    int x = 0;
    printf("%s", msg);
    scanf("%d", &x);
    return x;
}
int idx(int x)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (lab[i] == x)
            return i;
    }
    return -1;
}
void clr()
{
    int i;
    for (i = 0; i < M; i++)
        vis[i] = 0;
}
void dfs(int u)
{
    int i;
    vis[u] = 1;
    printf("%d ", lab[u]);
    for (i = 0; i < n; i++)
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
        printf("%d ", lab[u]);
        for (i = n - 1; i >= 0; i--)
        {
            if (a[u][i] && !vis[i])
                st[top++] = i;
        }
    }
}
void bfs(int s, int show)
{
    int q[M], front = 0, rear = 0, u, i;
    vis[s] = 1;
    q[rear++] = s;
    while (front < rear)
    {
        u = q[front++];
        if (show)
            printf("%d ", lab[u]);
        for (i = 0; i < n; i++)
        {
            if (a[u][i] && !vis[i])
            {
                vis[i] = 1;
                q[rear++] = i;
            }
        }
    }
}
int main()
{
    int c, x, y, i, j, k, s;
    for (;;)
    {
        printf("\n1.Create graph 2.Insert vertex 3.Insert edge 4.Delete edge 5.Display matrix\n"
               "6.DFS (recursive/iterative) 7.BFS 8.Search vertex 9.Reachable vertices\n"
               "10.Disconnected graph traversal 0.Exit\n");
        c = rd("Choice: ");
        switch (c)
        {
        case 1:
            for (i = 0; i < M; i++)
                for (j = 0; j < M; j++)
                    a[i][j] = 0;
            n = 0;
            k = rd("Number of vertices: ");
            if (k < 1 || k > M)
            {
                printf("Invalid number\n");
                break;
            }
            printf("Enter %d vertex values:\n", k);
            while (k--)
            {
                x = rd("");
                if (idx(x) >= 0)
                    printf("Duplicate %d skipped\n", x);
                else
                    lab[n++] = x;
            }
            printf("Graph created with %d vertices\n", n);
            break;
        case 2:
            if (n == M)
            {
                printf("Graph is full\n");
                break;
            }
            x = rd("Vertex value: ");
            if (idx(x) >= 0)
                printf("Vertex already exists\n");
            else
            {
                lab[n++] = x;
                printf("Vertex inserted\n");
            }
            break;
        case 3:
            x = rd("Vertex 1: ");
            y = rd("Vertex 2: ");
            i = idx(x);
            j = idx(y);
            if (i < 0 || j < 0)
                printf("Vertex not found\n");
            else if (i == j)
                printf("Self-loops not allowed\n");
            else if (a[i][j] == 1)
                printf("Edge already exists\n");
            else
            {
                a[i][j] = 1;
                a[j][i] = 1;
                printf("Edge inserted\n");
            }
            break;
        case 4:
            x = rd("Vertex 1: ");
            y = rd("Vertex 2: ");
            i = idx(x);
            j = idx(y);
            if (i < 0 || j < 0)
                printf("Vertex not found\n");
            else if (i == j)
                printf("Self-loops not allowed\n");
            else if (a[i][j] == 0)
                printf("No such edge\n");
            else
            {
                a[i][j] = 0;
                a[j][i] = 0;
                printf("Edge deleted\n");
            }
            break;
        case 5:
            if (n == 0)
            {
                printf("Graph is empty\n");
                break;
            }
            printf("\n    ");
            for (i = 0; i < n; i++)
                printf("%4d", lab[i]);
            printf("\n");
            for (i = 0; i < n; i++)
            {
                printf("%4d", lab[i]);
                for (j = 0; j < n; j++)
                    printf("%4d", a[i][j]);
                printf("\n");
            }
            break;
        case 6:
            k = rd("1.Recursive 2.Iterative: ");
            s = idx(rd("Start vertex: "));
            if (s < 0 || k < 1 || k > 2)
                printf("Invalid input\n");
            else
            {
                clr();
                if (k == 1)
                {
                    printf("Recursive DFS: ");
                    dfs(s);
                }
                else
                {
                    printf("Iterative DFS: ");
                    dfsi(s);
                }
                printf("\n");
            }
            break;
        case 7:
            s = idx(rd("Start vertex: "));
            if (s < 0)
                printf("Vertex not found\n");
            else
            {
                clr();
                printf("BFS: ");
                bfs(s, 1);
                printf("\n");
            }
            break;
        case 8:
            x = rd("Vertex to search: ");
            s = idx(x);
            if (s < 0)
                printf("Vertex %d NOT found\n", x);
            else
            {
                printf("Vertex %d found at index %d\nNeighbours: ", x, s);
                k = 0;
                for (j = 0; j < n; j++)
                {
                    if (a[s][j])
                    {
                        printf("%d ", lab[j]);
                        k++;
                    }
                }
                if (k == 0)
                    printf("(none)");
                printf("\nDegree: %d\n", k);
            }
            break;
        case 9:
            x = rd("Source vertex: ");
            s = idx(x);
            if (s < 0)
                printf("Vertex not found\n");
            else
            {
                clr();
                bfs(s, 0);
                printf("Reachable from %d: ", x);
                k = 0;
                for (i = 0; i < n; i++)
                {
                    if (vis[i])
                    {
                        printf("%d ", lab[i]);
                        k++;
                    }
                }
                printf("\nTotal reachable: %d of %d\n", k, n);
                if (k < n)
                {
                    printf("Unreachable: ");
                    for (i = 0; i < n; i++)
                    {
                        if (!vis[i])
                            printf("%d ", lab[i]);
                    }
                    printf("\n");
                }
            }
            break;
        case 10:
            if (n == 0)
            {
                printf("Graph is empty\n");
                break;
            }
            clr();
            printf("DFS traversal:\n");
            k = 0;
            for (i = 0; i < n; i++)
            {
                if (!vis[i])
                {
                    k++;
                    printf("  Component %d: ", k);
                    dfs(i);
                    printf("\n");
                }
            }
            clr();
            printf("BFS traversal:\n");
            k = 0;
            for (i = 0; i < n; i++)
            {
                if (!vis[i])
                {
                    k++;
                    printf("  Component %d: ", k);
                    bfs(i, 1);
                    printf("\n");
                }
            }
            printf("Total components: %d\n", k);
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
