#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAXV 20
#define INF (INT_MAX / 2)
#define MAXDEG 64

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

typedef struct FNode
{
    int vertex;
    int key;
    int degree;
    int mark;
    struct FNode *parent, *child, *left, *right;
} FNode;

typedef struct
{
    FNode *min;
    int n;
} FibHeap;

FNode *newFNode(int vertex, int key)
{
    FNode *x = (FNode *)malloc(sizeof(FNode));
    if (x == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    x->vertex = vertex;
    x->key = key;
    x->degree = 0;
    x->mark = 0;
    x->parent = x->child = NULL;
    x->left = x->right = x;
    return x;
}

void addToRootList(FibHeap *h, FNode *x)
{
    x->parent = NULL;
    if (h->min == NULL)
    {
        x->left = x->right = x;
        h->min = x;
    }
    else
    {
        x->right = h->min->right;
        x->left = h->min;
        h->min->right->left = x;
        h->min->right = x;
        if (x->key < h->min->key)
            h->min = x;
    }
}

void fibInsert(FibHeap *h, FNode *x)
{
    addToRootList(h, x);
    h->n++;
}

void fibLink(FNode *y, FNode *x)
{
    y->left->right = y->right;
    y->right->left = y->left;
    y->parent = x;
    y->mark = 0;
    if (x->child == NULL)
    {
        x->child = y;
        y->left = y->right = y;
    }
    else
    {
        y->right = x->child->right;
        y->left = x->child;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
}

void consolidate(FibHeap *h)
{
    FNode *A[MAXDEG] = {NULL};
    FNode *roots[4 * MAXV + 64];
    int cnt = 0;

    FNode *cur = h->min;
    do
    {
        roots[cnt++] = cur;
        cur = cur->right;
    } while (cur != h->min);

    for (int i = 0; i < cnt; i++)
    {
        FNode *x = roots[i];
        int d = x->degree;
        while (A[d] != NULL)
        {
            FNode *y = A[d];
            if (x->key > y->key)
            {
                FNode *t = x;
                x = y;
                y = t;
            }
            fibLink(y, x);
            A[d] = NULL;
            d++;
        }
        A[d] = x;
    }

    h->min = NULL;
    for (int i = 0; i < MAXDEG; i++)
    {
        if (A[i] != NULL)
        {
            A[i]->left = A[i]->right = A[i];
            addToRootList(h, A[i]);
        }
    }
}

FNode *fibExtractMin(FibHeap *h)
{
    FNode *z = h->min;
    if (z == NULL)
        return NULL;

    while (z->child != NULL)
    {
        FNode *c = z->child;
        if (c->right == c)
            z->child = NULL;
        else
        {
            z->child = c->right;
            c->left->right = c->right;
            c->right->left = c->left;
        }
        c->left = c->right = c;
        addToRootList(h, c);
    }

    if (z->right == z)
        h->min = NULL;
    else
    {
        z->left->right = z->right;
        z->right->left = z->left;
        h->min = z->right;
        consolidate(h);
    }
    h->n--;
    return z;
}

void cut(FibHeap *h, FNode *x, FNode *y)
{
    if (x->right == x)
        y->child = NULL;
    else
    {
        if (y->child == x)
            y->child = x->right;
        x->left->right = x->right;
        x->right->left = x->left;
    }
    y->degree--;
    x->left = x->right = x;
    x->mark = 0;
    addToRootList(h, x);
}

void cascadingCut(FibHeap *h, FNode *y)
{
    FNode *z = y->parent;
    if (z != NULL)
    {
        if (!y->mark)
            y->mark = 1;
        else
        {
            cut(h, y, z);
            cascadingCut(h, z);
        }
    }
}

void fibDecreaseKey(FibHeap *h, FNode *x, int newKey)
{
    if (newKey > x->key)
        return;
    x->key = newKey;
    FNode *y = x->parent;
    if (y != NULL && x->key < y->key)
    {
        cut(h, x, y);
        cascadingCut(h, y);
    }
    if (x->key < h->min->key)
        h->min = x;
}

typedef struct Edge
{
    int to, weight;
    struct Edge *next;
} Edge;

Edge *adj[MAXV];
int n = 0;
int directed = 0;

int dist[MAXV], pred[MAXV];
int hasResult = 0;
int srcVertex = -1;

void freeGraph(void)
{
    for (int i = 0; i < MAXV; i++)
    {
        Edge *e = adj[i];
        while (e != NULL)
        {
            Edge *nx = e->next;
            free(e);
            e = nx;
        }
        adj[i] = NULL;
    }
    n = 0;
    hasResult = 0;
}

int addEdgeOne(int u, int v, int w)
{
    Edge *e = (Edge *)malloc(sizeof(Edge));
    if (e == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    e->to = v;
    e->weight = w;
    e->next = adj[u];
    adj[u] = e;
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
        printf("Error: Dijkstra requires non-negative weights.\n");
        return 0;
    }
    addEdgeOne(u, v, w);
    if (!directed)
        addEdgeOne(v, u, w);
    return 1;
}

void inputGraph(void)
{
    int m, u, v, w;
    freeGraph();

    printf("Enter number of vertices (1-%d): ", MAXV);
    if (!readInt(&n) || n < 1 || n > MAXV)
    {
        printf("Invalid number of vertices.\n");
        n = 0;
        return;
    }
    printf("Is the graph directed? (1 = yes, 0 = no): ");
    if (!readInt(&directed) || (directed != 0 && directed != 1))
    {
        printf("Invalid choice.\n");
        directed = 0;
        n = 0;
        return;
    }
    printf("Enter number of edges: ");
    if (!readInt(&m) || m < 0 || m > 400)
    {
        printf("Invalid number of edges.\n");
        n = 0;
        return;
    }
    printf("Enter each edge as: from to weight (vertices are 0 to %d)\n", n - 1);
    for (int i = 0; i < m; i++)
    {
        printf("Edge %d: ", i + 1);
        if (!readInt(&u) || !readInt(&v) || !readInt(&w) || !addEdge(u, v, w))
            i--;
    }
    printf("Graph stored.\n");
}

void displayGraph(void)
{
    printf("\nAdjacency list (%s graph):\n", directed ? "directed" : "undirected");
    for (int i = 0; i < n; i++)
    {
        printf("  %d:", i);
        for (Edge *e = adj[i]; e != NULL; e = e->next)
            printf(" (%d, w=%d)", e->to, e->weight);
        printf("\n");
    }
}

void dijkstra(int src)
{
    FibHeap heap = {NULL, 0};
    FNode *nodeOf[MAXV];
    int done[MAXV];

    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        pred[i] = -1;
        done[i] = 0;
    }
    dist[src] = 0;

    for (int i = 0; i < n; i++)
    {
        nodeOf[i] = newFNode(i, dist[i]);
        fibInsert(&heap, nodeOf[i]);
    }

    printf("\nRunning Dijkstra from source %d:\n", src);
    while (heap.n > 0)
    {
        FNode *minNode = fibExtractMin(&heap);
        int u = minNode->vertex;
        done[u] = 1;

        if (dist[u] == INF)
        {
            printf("  Remaining vertices are unreachable. Stopping.\n");
            break;
        }
        printf("  Extract-Min: vertex %d (distance %d)\n", u, dist[u]);

        for (Edge *e = adj[u]; e != NULL; e = e->next)
        {
            int v = e->to;
            if (!done[v] && dist[u] + e->weight < dist[v])
            {
                if (dist[v] == INF)
                    printf("    Relax %d -> %d: distance INF -> %d (Decrease-Key)\n", u, v, dist[u] + e->weight);
                else
                    printf("    Relax %d -> %d: distance %d -> %d (Decrease-Key)\n", u, v, dist[v], dist[u] + e->weight);
                dist[v] = dist[u] + e->weight;
                pred[v] = u;
                fibDecreaseKey(&heap, nodeOf[v], dist[v]);
            }
        }
    }

    for (int i = 0; i < n; i++)
        free(nodeOf[i]);

    hasResult = 1;
    srcVertex = src;
}

void showDistances(void)
{
    printf("\nShortest distances from source %d:\n", srcVertex);
    printf("%-8s %-10s %s\n", "Vertex", "Distance", "Predecessor");
    printf("------------------------------\n");
    for (int i = 0; i < n; i++)
    {
        if (dist[i] == INF)
            printf("%-8d %-10s %s\n", i, "INF", "-");
        else if (pred[i] == -1)
            printf("%-8d %-10d %s\n", i, dist[i], "- (source)");
        else
            printf("%-8d %-10d %d\n", i, dist[i], pred[i]);
    }
    printf("\nUnreachable vertices: ");
    int any = 0;
    for (int i = 0; i < n; i++)
        if (dist[i] == INF)
        {
            printf("%d ", i);
            any = 1;
        }
    if (!any)
        printf("none");
    printf("\n");
}

void printPathRec(int v)
{
    if (pred[v] != -1)
    {
        printPathRec(pred[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

void showPath(int dest)
{
    if (dest < 0 || dest >= n)
    {
        printf("Invalid destination vertex.\n");
        return;
    }
    if (dist[dest] == INF)
    {
        printf("Vertex %d is unreachable from source %d. No path exists.\n", dest, srcVertex);
        return;
    }
    printf("Shortest path from %d to %d: ", srcVertex, dest);
    printPathRec(dest);
    printf("  (cost %d)\n", dist[dest]);
}

int main(void)
{
    int choice, v;

    do
    {
        printf("\n===== DIJKSTRA WITH FIBONACCI HEAP =====\n");
        printf("1. Create weighted graph (adjacency list)\n");
        printf("2. Display graph\n");
        printf("3. Run Dijkstra (enter source vertex)\n");
        printf("4. Show shortest distances and unreachable vertices\n");
        printf("5. Show shortest path to a destination\n");
        printf("0. Exit\n");
        printf("========================================\n");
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
            if (n == 0)
                printf("No graph yet.\n");
            else
                displayGraph();
            break;
        case 3:
            if (n == 0)
            {
                printf("No graph yet.\n");
                break;
            }
            printf("Enter source vertex (0-%d): ", n - 1);
            if (readInt(&v))
            {
                if (v < 0 || v >= n)
                    printf("Invalid source vertex.\n");
                else
                {
                    dijkstra(v);
                    showDistances();
                }
            }
            break;
        case 4:
            if (!hasResult)
                printf("Run Dijkstra first (option 3).\n");
            else
                showDistances();
            break;
        case 5:
            if (!hasResult)
            {
                printf("Run Dijkstra first (option 3).\n");
                break;
            }
            printf("Enter destination vertex (0-%d): ", n - 1);
            if (readInt(&v))
                showPath(v);
            break;
        case 0:
            freeGraph();
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
