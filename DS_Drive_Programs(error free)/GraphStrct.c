#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100

// Graph structure using adjacency matrix
typedef struct 
{
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int vertices[MAX_VERTICES]; // Store vertex values (labels)
    int numVertices;
} Graph;

// Initialize graph
void initGraph(Graph *g) 
{
    g->numVertices = 0;
    for (int i = 0; i < MAX_VERTICES; i++) 
    {
        g->vertices[i] = -1;
        for (int j = 0; j < MAX_VERTICES; j++) 
        {
            g->adjMatrix[i][j] = 0;
        }
    }
}

// Find index of a vertex value
int findVertexIndex(Graph *g, int value) 
{
    for (int i = 0; i < g->numVertices; i++) 
    {
        if (g->vertices[i] == value) return i;
    }
    return -1;
}

// 1. Graph creation (via vertex insertion)
void createGraph(Graph *g) 
{
    int n;
    printf("Enter number of vertices to create: ");
    if (scanf("%d", &n) != 1) return;
    
    if (n <= 0 || n > MAX_VERTICES) {
        printf("Invalid number of vertices (1-%d).\n", MAX_VERTICES);
        return;
    }
    
    initGraph(g);
    printf("Enter %d vertex values: ", n);
    for (int i = 0; i < n; i++) 
    {
        int val;
        scanf("%d", &val);
        if (findVertexIndex(g, val) != -1) 
        {
            printf("Duplicate vertex %d skipped.\n", val);
            i--;
            continue;
        }
        g->vertices[g->numVertices] = val;
        g->numVertices++;
    }
    printf("Graph created with %d vertices.\n", g->numVertices);
}

// 2. Vertex insertion
void insertVertex(Graph *g) 
{
    if (g->numVertices >= MAX_VERTICES) 
    {
        printf("Graph is full. Cannot add more vertices.\n");
        return;
    }
    
    int val;
    printf("Enter vertex value to insert: ");
    scanf("%d", &val);
    
    if (findVertexIndex(g, val) != -1) 
    {
        printf("Vertex %d already exists.\n", val);
        return;
    }
    
    g->vertices[g->numVertices] = val;
    // Initialize row and column for this new vertex
    for (int i = 0; i <= g->numVertices; i++) 
    {
        g->adjMatrix[g->numVertices][i] = 0;
        g->adjMatrix[i][g->numVertices] = 0;
    }
    g->numVertices++;
    printf("Vertex %d inserted successfully.\n", val);
}

// 3. Edge insertion (undirected)
void insertEdge(Graph *g) {
    int u, v;
    printf("Enter two vertices to connect (edge): ");
    scanf("%d %d", &u, &v);
    
    int i = findVertexIndex(g, u);
    int j = findVertexIndex(g, v);
    
    if (i == -1 || j == -1) 
    {
        printf("One or both vertices do not exist.\n");
        return;
    }
    
    if (i == j) 
    {
        printf("Self-loops not allowed.\n");
        return;
    }
    
    if (g->adjMatrix[i][j] == 1) 
    {
        printf("Edge already exists between %d and %d.\n", u, v);
        return;
    }
    
    g->adjMatrix[i][j] = 1;
    g->adjMatrix[j][i] = 1; // Undirected graph
    printf("Edge inserted between %d and %d.\n", u, v);
}

// 4. Edge deletion
void deleteEdge(Graph *g) 
{
    int u, v;
    printf("Enter two vertices to remove edge between: ");
    scanf("%d %d", &u, &v);
    
    int i = findVertexIndex(g, u);
    int j = findVertexIndex(g, v);
    
    if (i == -1 || j == -1) 
    {
        printf("One or both vertices do not exist.\n");
        return;
    }
    
    if (g->adjMatrix[i][j] == 0) 
    {
        printf("No edge exists between %d and %d.\n", u, v);
        return;
    }
    
    g->adjMatrix[i][j] = 0;
    g->adjMatrix[j][i] = 0;
    printf("Edge deleted between %d and %d.\n", u, v);
}

// 5. Display adjacency matrix
void displayAdjMatrix(Graph *g) 
{
    if (g->numVertices == 0) 
    {
        printf("Graph is empty.\n");
        return;
    }
    
    printf("\n--- Adjacency Matrix ---\n\n");
    
    // Header row
    printf("      ");
    for (int i = 0; i < g->numVertices; i++) 
    {
        printf("%4d", g->vertices[i]);
    }
    printf("\n");
    
    // Separator
    printf(" ");
    for (int i = 0; i < g->numVertices; i++) 
    {
        printf("------");
    }
    printf("\n");
    
    // Matrix rows
    for (int i = 0; i < g->numVertices; i++) 
    {
        printf("%4d |", g->vertices[i]);
        for (int j = 0; j < g->numVertices; j++) 
        {
            printf("%4d", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

// Recursive DFS helper
void dfsRecursiveHelper(Graph *g, int idx, int visited[]) 
{
    visited[idx] = 1;
    printf("%d ", g->vertices[idx]);
    
    for (int i = 0; i < g->numVertices; i++) 
    {
        if (g->adjMatrix[idx][i] == 1 && !visited[i]) 
        {
            dfsRecursiveHelper(g, i, visited);
        }
    }
}

// 6a. Recursive DFS
void dfsRecursive(Graph *g, int startVertex) 
{
    int startIdx = findVertexIndex(g, startVertex);
    if (startIdx == -1) 
    {
        printf("Start vertex %d not found.\n", startVertex);
        return;
    }
    
    int visited[MAX_VERTICES] = {0};
    printf("Recursive DFS starting from %d: ", startVertex);
    dfsRecursiveHelper(g, startIdx, visited);
    printf("\n");
}

// 6b. Iterative DFS using stack
void dfsIterative(Graph *g, int startVertex) 
{
    int startIdx = findVertexIndex(g, startVertex);
    if (startIdx == -1) 
    {
        printf("Start vertex %d not found.\n", startVertex);
        return;
    }
    
    int visited[MAX_VERTICES] = {0};
    int stack[MAX_VERTICES];
    int top = -1;
    
    printf("Iterative DFS starting from %d: ", startVertex);
    
    visited[startIdx] = 1;
    stack[++top] = startIdx;
    
    while (top >= 0) 
    {
        int curr = stack[top--];
        printf("%d ", g->vertices[curr]);
        
        // Push neighbors in reverse order to visit them in original order
        for (int i = g->numVertices - 1; i >= 0; i--) 
        {
            if (g->adjMatrix[curr][i] == 1 && !visited[i]) 
            {
                visited[i] = 1;
                stack[++top] = i;
            }
        }
    }
    printf("\n");
}

// 7. BFS traversal using queue
void bfs(Graph *g, int startVertex) 
{
    int startIdx = findVertexIndex(g, startVertex);
    if (startIdx == -1) {
        printf("Start vertex %d not found.\n", startVertex);
        return;
    }
    
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;
    
    printf("BFS starting from %d: ", startVertex);
    
    visited[startIdx] = 1;
    queue[rear++] = startIdx;
    
    while (front < rear) 
    {
        int curr = queue[front++];
        printf("%d ", g->vertices[curr]);
        
        for (int i = 0; i < g->numVertices; i++) 
        {
            if (g->adjMatrix[curr][i] == 1 && !visited[i]) 
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

// 8. Search for a vertex
void searchVertex(Graph *g) 
{
    int val;
    printf("Enter vertex to search: ");
    scanf("%d", &val);
    
    int idx = findVertexIndex(g, val);
    if (idx == -1) {
        printf("Vertex %d NOT found in the graph.\n", val);
        return;
    }
    
    printf("Vertex %d found at index %d.\n", val, idx);
    
    // Display its neighbors
    printf("Neighbors: ");
    int count = 0;
    for (int i = 0; i < g->numVertices; i++) 
    {
        if (g->adjMatrix[idx][i] == 1) {
            printf("%d ", g->vertices[i]);
            count++;
        }
    }
    if (count == 0) printf("(none)");
    printf("\nDegree: %d\n", count);
}

// 9. Find all vertices reachable from a given source
void findReachable(Graph *g, int startVertex) 
{
    int startIdx = findVertexIndex(g, startVertex);
    if (startIdx == -1) 
    {
        printf("Source vertex %d not found.\n", startVertex);
        return;
    }
    
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0, rear = 0;
    
    visited[startIdx] = 1;
    queue[rear++] = startIdx;
    
    printf("Vertices reachable from %d: ", startVertex);
    int count = 0;
    
    while (front < rear) 
    {
        int curr = queue[front++];
        printf("%d ", g->vertices[curr]);
        count++;
        
        for (int i = 0; i < g->numVertices; i++) 
        {
            if (g->adjMatrix[curr][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    
    printf("\nTotal reachable vertices: %d out of %d\n", count, g->numVertices);
    
    // Show unreachable vertices
    if (count < g->numVertices) 
    {
        printf("Unreachable vertices: ");
        for (int i = 0; i < g->numVertices; i++) 
        {
            if (!visited[i]) printf("%d ", g->vertices[i]);
        }
        printf("\n");
    }
}

// 10. Traverse a disconnected graph (DFS-based)
void traverseDisconnected(Graph *g) 
{
    if (g->numVertices == 0) {
        printf("Graph is empty.\n");
        return;
    }
    
    int visited[MAX_VERTICES] = {0};
    int componentCount = 0;
    
    printf("\n--- Traversing Disconnected Graph ---\n");
    
    for (int i = 0; i < g->numVertices; i++) 
    {
        if (!visited[i]) 
        {
            componentCount++;
            printf("Component %d: ", componentCount);
            dfsRecursiveHelper(g, i, visited);
            printf("\n");
        }
    }
    
    printf("Total connected components: %d\n", componentCount);
}

// Menu
void displayMenu() 
{
    printf("\n========== GRAPH MENU ==========\n");
    printf("1. Create graph (multiple vertices)\n");
    printf("2. Insert a vertex\n");
    printf("3. Insert an edge\n");
    printf("4. Delete an edge\n");
    printf("5. Display adjacency matrix\n");
    printf("6. Recursive DFS or Iterative DFS (using stack)\n");
    printf("7. BFS traversal\n");
    printf("8. Search for a vertex\n");
    printf("9. Find all reachable vertices from source\n");
    printf("10. Traverse disconnected graph\n");
    printf("0. Exit\n");
    printf("================================\n");
    printf("Enter your choice: ");
}

int main() 
{
    Graph g;
    initGraph(&g);
    
    int choice, startVertex;
    
    while (1) 
    {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) 
{
            case 1:
                createGraph(&g);
                break;
                
            case 2:
                insertVertex(&g);
                break;
                
            case 3:
                insertEdge(&g);
                break;
                
            case 4:
                deleteEdge(&g);
                break;
                
            case 5:
                displayAdjMatrix(&g);
                break;
                
            case 6: // For menus with 6a/6b, treat '6' as choice too
                printf("Choose: 1 for Recursive DFS, 2 for Iterative DFS: ");
                int sub;
                scanf("%d", &sub);
                printf("Enter start vertex: ");
                scanf("%d", &startVertex);
                if (sub == 1) dfsRecursive(&g, startVertex);
                else if (sub == 2) dfsIterative(&g, startVertex);
                else printf("Invalid sub-choice.\n");
                break;
                
            case 7:
                printf("Enter start vertex for BFS: ");
                scanf("%d", &startVertex);
                bfs(&g, startVertex);
                break;
                
            case 8:
                searchVertex(&g);
                break;
                
            case 9:
                printf("Enter source vertex: ");
                scanf("%d", &startVertex);
                findReachable(&g, startVertex);
                break;
                
            case 10:
                traverseDisconnected(&g);
                break;
                
            case 0:
                printf("Exiting program.\n");
                return 0;
                
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    
    return 0;
}



