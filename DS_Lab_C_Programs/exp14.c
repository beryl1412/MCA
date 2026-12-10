#include<stdio.h>
#include<stdlib.h>
#define M 100
typedef struct edge
{
    int v;
    struct edge *nx;
} E;
E *adj[M];
int lab[M];
int vis[M];
int n;
int D;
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
int hasEdge(int i, int j)
{
    E *p;
    for (p = adj[i]; p != NULL; p = p->nx)
    {
        if (p->v == j)
            return 1;
    }
    return 0;
}
void addEdge(int i, int j)
{
    E *p = malloc(sizeof(E)), *last;
    p->v = j;
    p->nx = NULL;
    if (adj[i] == NULL)
        adj[i] = p;
    else
    {
        last = adj[i];
        while (last->nx != NULL)
            last = last->nx;
        last->nx = p;
    }
}
void delEdge(int i, int j)
{
    E *cur = adj[i], *prev = NULL;
    while (cur != NULL && cur->v != j)
    {
        prev = cur;
        cur = cur->nx;
    }
    if (cur == NULL)
        return;
    if (prev == NULL)
        adj[i] = cur->nx;
    else
        prev->nx = cur->nx;
    free(cur);
}
void freeGraph()
{
    int i;
    E *t;
    for (i = 0; i < n; i++)
    {
        while (adj[i] != NULL)
        {
            t = adj[i];
            adj[i] = t->nx;
            free(t);
        }
    }
    n = 0;
}
void dfs(int u)
{
    E *p;
    vis[u] = 1;
    printf("%d ", lab[u]);
    for (p = adj[u]; p != NULL; p = p->nx)
    {
        if (!vis[p->v])
            dfs(p->v);
    }
}
void dfsi(int s)
{
    int st[M * M], top = 0, u, k, nb[M];
    E *p;
    st[top++] = s;
    while (top > 0)
    {
        u = st[--top];
        if (vis[u])
            continue;
        vis[u] = 1;
        printf("%d ", lab[u]);
        k = 0;
        for (p = adj[u]; p != NULL; p = p->nx)
            nb[k++] = p->v;
        while (k > 0)
        {
            k--;
            if (!vis[nb[k]])
                st[top++] = nb[k];
        }
    }
}
void bfs(int s, int show)
{
    int q[M], front = 0, rear = 0, u;
    E *p;
    vis[s] = 1;
    q[rear++] = s;
    while (front < rear)
    {
        u = q[front++];
        if (show)
            printf("%d ", lab[u]);
        for (p = adj[u]; p != NULL; p = p->nx)
        {
            if (!vis[p->v])
            {
                vis[p->v] = 1;
                q[rear++] = p->v;
            }
        }
    }
}
int main()
{
    int c, x, y, i, j, k, s;
    char *word, *total;
    E *p;
    for (;;)
    {
        printf("\n1.Create graph 2.Insert vertex 3.Insert edge 4.Delete edge 5.Display adjacency list\n"
               "6.DFS (recursive/iterative) 7.BFS 8.Search vertex 9.Reachable vertices\n"
               "10.Disconnected graph traversal 0.Exit\n");
        c = rd("Choice: ");
        switch (c)
        {
        case 1:
            freeGraph();
            D = (rd("Directed? (1=yes, 0=no): ") != 0);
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
            if (D)
                printf("Directed graph created with %d vertices\n", n);
            else
                printf("Undirected graph created with %d vertices\n", n);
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
                lab[n] = x;
                adj[n] = NULL;
                n++;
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
            else if (hasEdge(i, j))
                printf("Edge already exists\n");
            else
            {
                addEdge(i, j);
                if (!D)
                    addEdge(j, i);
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
            else if (!hasEdge(i, j))
                printf("No such edge\n");
            else
            {
                delEdge(i, j);
                if (!D)
                    delEdge(j, i);
                printf("Edge deleted\n");
            }
            break;
        case 5:
            if (n == 0)
            {
                printf("Graph is empty\n");
                break;
            }
            for (i = 0; i < n; i++)
            {
                printf("%d", lab[i]);
                for (p = adj[i]; p != NULL; p = p->nx)
                    printf(" -> %d", lab[p->v]);
                printf(" -> NULL\n");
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
                for (p = adj[s]; p != NULL; p = p->nx)
                {
                    printf("%d ", lab[p->v]);
                    k++;
                }
                if (k == 0)
                    printf("(none)");
                if (D)
                    printf("\nDegree (out): %d\n", k);
                else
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
            if (D)
            {
                word = "Tree";
                total = "traversal trees";
            }
            else
            {
                word = "Component";
                total = "components";
            }
            clr();
            printf("DFS traversal:\n");
            k = 0;
            for (i = 0; i < n; i++)
            {
                if (!vis[i])
                {
                    k++;
                    printf("  %s %d: ", word, k);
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
                    printf("  %s %d: ", word, k);
                    bfs(i, 1);
                    printf("\n");
                }
            }
            printf("Total %s: %d\n", total, k);
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
