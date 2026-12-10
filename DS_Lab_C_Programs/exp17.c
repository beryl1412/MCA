#include <stdio.h>
#include <stdlib.h>

#define MAXV 20
#define MAXE 200

typedef struct
{
    int u, v, w;
} Edge;

Edge edges[MAXE];
int n = 0;
int edgeCnt = 0;

int parent[MAXV];
int rnk[MAXV];

void makeSets(void)
{
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
        rnk[i] = 0;
    }
}

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

void unionSets(int a, int b)
{
    if (rnk[a] < rnk[b])
        parent[a] = b;
    else if (rnk[a] > rnk[b])
        parent[b] = a;
    else
    {
        parent[b] = a;
        rnk[a]++;
    }
}

void merge(Edge arr[], int l, int m, int r)
{
    Edge tmp[MAXE];
    int i = l, j = m + 1, k = 0;
    while (i <= m && j <= r)
    {
        if (arr[i].w <= arr[j].w)
            tmp[k++] = arr[i++];
        else
            tmp[k++] = arr[j++];
    }
    while (i <= m)
        tmp[k++] = arr[i++];
    while (j <= r)
        tmp[k++] = arr[j++];
    for (i = 0; i < k; i++)
        arr[l + i] = tmp[i];
}

void mergeSort(Edge arr[], int l, int r)
{
    if (l >= r)
        return;
    int m = (l + r) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    merge(arr, l, m, r);
}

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

int addEdge(int u, int v, int w)
{
    if (u < 0 || u >= n || v < 0 || v >= n)
    {
        printf("Error: vertices must be between 0 and %d.\n", n - 1);
        return 0;
    }
    if (w < 0)
    {
        printf("Error: weight must not be negative.\n");
        return 0;
    }
    if (edgeCnt >= MAXE)
    {
        printf("Error: too many edges (max %d).\n", MAXE);
        return 0;
    }
    edges[edgeCnt].u = u;
    edges[edgeCnt].v = v;
    edges[edgeCnt].w = w;
    edgeCnt++;
    return 1;
}

void inputGraph(void)
{
    int m, u, v, w;
    n = 0;
    edgeCnt = 0;

    printf("Enter number of vertices (1-%d): ", MAXV);
    if (!readInt(&n) || n < 1 || n > MAXV)
    {
        printf("Invalid number of vertices.\n");
        n = 0;
        return;
    }
    printf("Enter number of edges (0-%d): ", MAXE);
    if (!readInt(&m) || m < 0 || m > MAXE)
    {
        printf("Invalid number of edges.\n");
        n = 0;
        return;
    }
    printf("Enter each edge as: vertex1 vertex2 weight (vertices are 0 to %d)\n", n - 1);
    for (int i = 0; i < m; i++)
    {
        printf("Edge %d: ", i + 1);
        if (!readInt(&u) || !readInt(&v) || !readInt(&w) || !addEdge(u, v, w))
            i--;
    }
    printf("Graph stored.\n");
}

void displayEdges(void)
{
    printf("\nEdge list (%d vertices, %d edges):\n", n, edgeCnt);
    for (int i = 0; i < edgeCnt; i++)
        printf("  %d - %d  (weight %d)\n", edges[i].u, edges[i].v, edges[i].w);
}

void kruskal(void)
{
    if (n == 0)
    {
        printf("No graph entered yet.\n");
        return;
    }

    Edge sorted[MAXE];
    for (int i = 0; i < edgeCnt; i++)
        sorted[i] = edges[i];
    if (edgeCnt > 1)
        mergeSort(sorted, 0, edgeCnt - 1);

    makeSets();

    printf("\nEdges in sorted order (by weight):\n");
    printf("%-4s %-10s %-8s %s\n", "No.", "Edge", "Weight", "Decision");
    printf("------------------------------------------------------------\n");

    int accepted = 0;
    long total = 0;
    Edge mst[MAXV];

    for (int i = 0; i < edgeCnt; i++)
    {
        int u = sorted[i].u, v = sorted[i].v, w = sorted[i].w;
        char label[16];
        snprintf(label, sizeof(label), "%d - %d", u, v);

        if (u == v)
        {
            printf("%-4d %-10s %-8d REJECTED (self-loop)\n", i + 1, label, w);
            continue;
        }

        int ru = find(u), rv = find(v);
        if (ru == rv)
        {
            printf("%-4d %-10s %-8d REJECTED (cycle: %d and %d are already connected, same root %d)\n",
                   i + 1, label, w, u, v, ru);
        }
        else
        {
            unionSets(ru, rv);
            mst[accepted++] = sorted[i];
            total += w;
            printf("%-4d %-10s %-8d ACCEPTED\n", i + 1, label, w);
        }
    }
    printf("------------------------------------------------------------\n");

    if (accepted == n - 1)
    {
        printf("\nMinimum spanning tree edges:\n");
        for (int i = 0; i < accepted; i++)
            printf("  %d - %d  (weight %d)\n", mst[i].u, mst[i].v, mst[i].w);
        printf("Total cost of MST = %ld\n", total);
    }
    else
    {
        printf("\nThe graph is disconnected (%d components). No spanning tree exists.\n", n - accepted);
        printf("Minimum spanning forest cost = %ld (%d edges)\n", total, accepted);
    }
}

int main(void)
{
    int choice;

    do
    {
        printf("\n========= KRUSKAL'S ALGORITHM (DSU) =========\n");
        printf("1. Enter a graph\n");
        printf("2. Find MST using Kruskal's algorithm\n");
        printf("3. Display edge list\n");
        printf("0. Exit\n");
        printf("=============================================\n");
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
            kruskal();
            break;
        case 3:
            if (n == 0)
                printf("No graph entered yet.\n");
            else
                displayEdges();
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
