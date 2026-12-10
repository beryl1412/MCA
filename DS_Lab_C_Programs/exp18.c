#include <stdio.h>
#include <stdlib.h>

#define MAX 30

int adj[MAX][MAX];
int adjT[MAX][MAX];
int n = 0;

int visited[MAX];
int stack[MAX];
int top = -1;

int readInt(int *out)
{
    int r = scanf("%d", out);
    if (r == EOF)
    {
        printf("\nInput ended. Exiting.\n");
        exit(0);
    }
    if (r != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        printf("Invalid input. Please enter an integer.\n");
        return 0;
    }
    return 1;
}

void clearGraph(void)
{
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            adj[i][j] = adjT[i][j] = 0;
    n = 0;
}

int addEdge(int u, int v)
{
    if (u < 0 || u >= n || v < 0 || v >= n)
    {
        printf("Error: vertices must be between 0 and %d.\n", n - 1);
        return 0;
    }
    adj[u][v] = 1;
    return 1;
}

void inputGraph(void)
{
    int m, u, v;
    clearGraph();

    printf("Enter number of vertices (1-%d): ", MAX);
    if (!readInt(&n) || n < 1 || n > MAX)
    {
        printf("Invalid number of vertices.\n");
        n = 0;
        return;
    }
    printf("Enter number of directed edges: ");
    if (!readInt(&m) || m < 0 || m > n * n)
    {
        printf("Invalid number of edges.\n");
        clearGraph();
        return;
    }
    printf("Enter each edge as: from to (vertices are 0 to %d)\n", n - 1);
    for (int i = 0; i < m; i++)
    {
        printf("Edge %d: ", i + 1);
        if (!readInt(&u) || !readInt(&v) || !addEdge(u, v))
            i--;
    }
    printf("Graph stored.\n");
}

void push(int x) { stack[++top] = x; }
int pop(void) { return stack[top--]; }

void dfs1(int u)
{
    visited[u] = 1;
    for (int v = 0; v < n; v++)
        if (adj[u][v] && !visited[v])
            dfs1(v);
    push(u);
}

void dfs2(int u, int comp[], int *cnt)
{
    visited[u] = 1;
    comp[(*cnt)++] = u;
    for (int v = 0; v < n; v++)
        if (adjT[u][v] && !visited[v])
            dfs2(v, comp, cnt);
}

void kosaraju(void)
{
    if (n == 0)
    {
        printf("No graph entered yet.\n");
        return;
    }

    printf("\nOriginal graph edges:\n");
    int any = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (adj[i][j])
            {
                printf("  %d -> %d\n", i, j);
                any = 1;
            }
    if (!any)
        printf("  (no edges)\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adjT[j][i] = adj[i][j];

    printf("\nTranspose graph edges:\n");
    any = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (adjT[i][j])
            {
                printf("  %d -> %d\n", i, j);
                any = 1;
            }
    if (!any)
        printf("  (no edges)\n");

    top = -1;
    for (int i = 0; i < n; i++)
        visited[i] = 0;
    for (int i = 0; i < n; i++)
        if (!visited[i])
            dfs1(i);

    printf("\nVertices in stack (top to bottom): ");
    for (int i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    int count = 0;
    printf("\n--- Strongly Connected Components ---\n");
    while (top >= 0)
    {
        int u = pop();
        if (!visited[u])
        {
            int comp[MAX], cnt = 0;
            dfs2(u, comp, &cnt);
            count++;
            printf("SCC %d: { ", count);
            for (int i = 0; i < cnt; i++)
                printf("%d ", comp[i]);
            printf("}\n");
        }
    }
    printf("Number of SCCs = %d\n", count);
}

int main(void)
{
    int choice;

    do
    {
        printf("\n========= STRONGLY CONNECTED COMPONENTS =========\n");
        printf("1. Enter a directed graph\n");
        printf("2. Find SCCs (Kosaraju's algorithm)\n");
        printf("0. Exit\n");
        printf("=================================================\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
        {
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            inputGraph();
            break;
        case 2:
            kosaraju();
            break;
        case 0:
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
