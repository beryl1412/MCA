#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 20
#define INF INT_MAX

int graph[MAX][MAX];
int n = 0;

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
            graph[i][j] = 0;
    n = 0;
}

int addEdge(int u, int v, int w)
{
    if (u < 0 || u >= n || v < 0 || v >= n)
    {
        printf("Error: vertices must be between 0 and %d.\n", n - 1);
        return 0;
    }
    if (u == v)
    {
        printf("Error: self-loops are not allowed.\n");
        return 0;
    }
    if (w <= 0)
    {
        printf("Error: weight must be a positive integer.\n");
        return 0;
    }
    if (graph[u][v] != 0)
    {
        printf("Error: edge %d-%d already exists.\n", u, v);
        return 0;
    }
    graph[u][v] = w;
    graph[v][u] = w;
    return 1;
}

void inputGraph(void)
{
    int edges, u, v, w;
    clearGraph();

    printf("Enter number of vertices (1-%d): ", MAX);
    if (!readInt(&n) || n < 1 || n > MAX)
    {
        printf("Invalid number of vertices.\n");
        n = 0;
        return;
    }

    int maxEdges = n * (n - 1) / 2;
    printf("Enter number of edges (0-%d): ", maxEdges);
    if (!readInt(&edges) || edges < 0 || edges > maxEdges)
    {
        printf("Invalid number of edges.\n");
        clearGraph();
        return;
    }

    printf("Enter each edge as: vertex1 vertex2 weight (vertices are 0 to %d)\n", n - 1);
    for (int i = 0; i < edges; i++)
    {
        printf("Edge %d: ", i + 1);
        if (!readInt(&u) || !readInt(&v) || !readInt(&w) || !addEdge(u, v, w))
        {
            i--;
        }
    }
    printf("Graph stored.\n");
}

void displayMatrix(void)
{
    printf("\nAdjacency matrix (0 = no edge):\n     ");
    for (int j = 0; j < n; j++)
        printf("%4d", j);
    printf("\n");
    for (int i = 0; i < n; i++)
    {
        printf("%4d ", i);
        for (int j = 0; j < n; j++)
            printf("%4d", graph[i][j]);
        printf("\n");
    }
}

void prim(int start)
{
    int parent[MAX];
    int key[MAX];
    int inMST[MAX];
    int total = 0;

    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = 0;
    }
    key[start] = 0;

    printf("\nMST edges (starting from vertex %d):\n", start);
    printf("%-8s %-8s %-8s\n", "From", "To", "Weight");
    printf("--------------------------\n");

    for (int count = 0; count < n; count++)
    {

        int u = -1;
        for (int v = 0; v < n; v++)
        {
            if (!inMST[v] && key[v] != INF && (u == -1 || key[v] < key[u]))
                u = v;
        }

        if (u == -1)
        {
            printf("\nThe graph is disconnected. No spanning tree exists.\n");
            return;
        }

        inMST[u] = 1;

        if (parent[u] != -1)
        {
            printf("%-8d %-8d %-8d\n", parent[u], u, graph[parent[u]][u]);
            total += graph[parent[u]][u];
        }

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("--------------------------\n");
    printf("Total cost of MST = %d\n", total);
}

void runPrim(void)
{
    int start;
    if (n == 0)
    {
        printf("No graph entered yet.\n");
        return;
    }
    displayMatrix();
    printf("Enter starting vertex (0-%d): ", n - 1);
    if (!readInt(&start))
        return;
    if (start < 0 || start >= n)
    {
        printf("Invalid starting vertex.\n");
        return;
    }
    prim(start);
}

int main(void)
{
    int choice;

    do
    {
        printf("\n========= PRIM'S ALGORITHM =========\n");
        printf("1. Enter a graph\n");
        printf("2. Find MST (choose starting vertex)\n");
        printf("0. Exit\n");
        printf("====================================\n");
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
            runPrim();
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
