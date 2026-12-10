#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Disjoint Set structure
typedef struct 
{
    int parent[MAX_SIZE];
    int rank[MAX_SIZE];
    int size[MAX_SIZE]; // Size of each set (valid only for roots)
    int exists[MAX_SIZE]; // Track which elements exist
    int n; // Number of elements
} DisjointSet;

// Initialize the Disjoint Set
void initDisjointSet(DisjointSet *ds) 
{
    ds->n = 0;
    for (int i = 0; i < MAX_SIZE; i++) 
    {
        ds->parent[i] = -1;
        ds->rank[i] = 0;
        ds->size[i] = 0;
        ds->exists[i] = 0;
    }
}

// 2. Make-Set / Create-Set for an individual element
void makeSet(DisjointSet *ds, int x) 
{
    if (x < 0 || x >= MAX_SIZE) 
    {
        printf("Error: Element %d is out of range (0-%d)\n", x, MAX_SIZE - 1);
        return;
    }
    if (ds->exists[x]) 
    {
        printf("Element %d already exists.\n", x);
        return;
    }
    ds->parent[x] = x;
    ds->rank[x] = 0;
    ds->size[x] = 1;
    ds->exists[x] = 1;
    ds->n++;
    printf("Set created for element %d\n", x);
}

// 3. Find with path compression
int find(DisjointSet *ds, int x) 
{
    if (x < 0 || x >= MAX_SIZE || !ds->exists[x]) 
    {
        return -1;
    }
    if (ds->parent[x] != x) 
    {
        ds->parent[x] = find(ds, ds->parent[x]); // Path compression
    }
    return ds->parent[x];
}

// 4. Union by rank (returns 1 on success, 0 if already same set)
int unionSets(DisjointSet *ds, int x, int y) 
{
    int rootX = find(ds, x);
    int rootY = find(ds, y);
    
    if (rootX == -1 || rootY == -1) 
    {
        printf("Error: One or both elements do not exist.\n");
        return 0;
    }
    
    if (rootX == rootY) 
    {
        printf("Elements %d and %d are already in the same set.\n", x, y);
        return 0;
    }
    
    // Union by rank
    if (ds->rank[rootX] < ds->rank[rootY]) 
    {
        ds->parent[rootX] = rootY;
        ds->size[rootY] += ds->size[rootX];
    } else if (ds->rank[rootX] > ds->rank[rootY]) 
    {
        ds->parent[rootY] = rootX;
        ds->size[rootX] += ds->size[rootY];
    } else {
        ds->parent[rootY] = rootX;
        ds->size[rootX] += ds->size[rootY];
        ds->rank[rootX]++;
    }
    
    printf("Union successful: %d and %d are now in the same set.\n", x, y);
    return 1;
}

// 5. Check if two elements belong to same set
int isSameSet(DisjointSet *ds, int x, int y) 
{
    int rootX = find(ds, x);
    int rootY = find(ds, y);
    if (rootX == -1 || rootY == -1) return 0;
    return rootX == rootY;
}

// 1. Create collection of disjoint sets
void createCollection(DisjointSet *ds) 
{
    int numElements;
    printf("Enter number of elements: ");
    scanf("%d", &numElements);
    
    if (numElements <= 0 || numElements > MAX_SIZE) 
    {
        printf("Invalid number of elements.\n");
        return;
    }
    
    printf("Enter %d elements: ", numElements);
    for (int i = 0; i < numElements; i++) 
    {
        int val;
        scanf("%d", &val);
        makeSet(ds, val);
    }
    printf("Collection now contains %d elements.\n", ds->n);
}

// 6. Display representative of every element
void displayRepresentatives(DisjointSet *ds) 
{
    if (ds->n == 0) {
        printf("No elements present.\n");
        return;
    }
    
    printf("\n--- Representative of Each Element ---\n");
    printf("%-10s %-15s\n", "Element", "Representative");
    printf("------------------------------------\n");
    
    for (int i = 0; i < MAX_SIZE; i++) 
    {
        if (ds->exists[i]) {
            printf("%-10d %-15d\n", i, find(ds, i));
        }
    }
}

// 7. Display all disjoint sets and their members
void displayAllSets(DisjointSet *ds)
{
    if (ds->n == 0) 
    {
        printf("No elements present.\n");
        return;
    }
    
    int visited[MAX_SIZE] = {0};
    int setCount = 0;
    
    printf("\n--- All Disjoint Sets ---\n");
    
    for (int i = 0; i < MAX_SIZE; i++) 
    {
        if (ds->exists[i]) 
        {
            int root = find(ds, i);
            if (!visited[root]) 
            {
                visited[root] = 1;
                setCount++;
                printf("Set %d (Root: %d): { ", setCount, root);
                for (int j = 0; j < MAX_SIZE; j++) 
                {
                    if (ds->exists[j] && find(ds, j) == root) 
                    {
                        printf("%d ", j);
                    }
                }
                printf("}\n");
            }
        }
    }
    printf("Total sets: %d\n", setCount);
}

// 8. Insert new element
void insertElement(DisjointSet *ds) 
{
    int x;
    printf("Enter new element to insert: ");
    scanf("%d", &x);
    makeSet(ds, x);
}

// 9. Count number of disjoint sets
int countSets(DisjointSet *ds) 
{
    int count = 0;
    for (int i = 0; i < MAX_SIZE; i++) 
    {
        if (ds->exists[i] && ds->parent[i] == i) 
        {
            count++;
        }
    }
    return count;
}

// 10. Display size/cardinality of each set
void displaySetSizes(DisjointSet *ds) 
{
    if (ds->n == 0) 
    {
        printf("No elements present.\n");
        return;
    }
    
    int visited[MAX_SIZE] = {0};
    
    printf("\n--- Size of Each Set ---\n");
    printf("%-10s %-15s\n", "Root", "Cardinality");
    printf("------------------------------------\n");
    
    for (int i = 0; i < MAX_SIZE; i++) 
    {
        if (ds->exists[i]) 
        {
            int root = find(ds, i);
            if (!visited[root]) 
            {
                visited[root] = 1;
                printf("%-10d %-15d\n", root, ds->size[root]);
            }
        }
    }
}

// Menu
void displayMenu() 
{
    printf("\n========= DISJOINT SET MENU =========\n");
    printf("1. Create a collection of disjoint sets\n");
    printf("2. Make-Set (create set for element)\n");
    printf("3. Find representative of an element\n");
    printf("4. Union two disjoint sets\n");
    printf("5. Check if two elements are in same set\n");
    printf("6. Display representative of every element\n");
    printf("7. Display all disjoint sets and members\n");
    printf("8. Insert a new element (singleton set)\n");
    printf("9. Count number of disjoint sets\n");
    printf("10. Display size/cardinality of each set\n");
    printf("0. Exit\n");
    printf("======================================\n");
    printf("Enter your choice: ");
}

int main() 
{
    DisjointSet ds;
    initDisjointSet(&ds);
    
    int choice, x, y;
    
    while (1) 
    {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createCollection(&ds);
                break;
                
            case 2:
                printf("Enter element to create set for: ");
                scanf("%d", &x);
                makeSet(&ds, x);
                break;
                
            case 3:
                printf("Enter element to find representative: ");
                scanf("%d", &x);
                {
                    int root = find(&ds, x);
                    if (root == -1)
                        printf("Element %d does not exist.\n", x);
                    else
                        printf("Representative of %d is: %d\n", x, root);
                }
                break;
                
            case 4:
                printf("Enter two elements to union: ");
                scanf("%d %d", &x, &y);
                unionSets(&ds, x, y);
                break;
                
            case 5:
                printf("Enter two elements to check: ");
                scanf("%d %d", &x, &y);
                if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE || !ds.exists[x] || !ds.exists[y]) 
                {
                    printf("One or both elements do not exist.\n");
                } else if (isSameSet(&ds, x, y)) 
                {
                    printf("Elements %d and %d ARE in the same set.\n", x, y);
                } else {
                    printf("Elements %d and %d are NOT in the same set.\n", x, y);
                }
                break;
                
            case 6:
                displayRepresentatives(&ds);
                break;
                
            case 7:
                displayAllSets(&ds);
                break;
                
            case 8:
                insertElement(&ds);
                break;
                
            case 9:
                printf("Number of disjoint sets: %d\n", countSets(&ds));
                break;
                
            case 10:
                displaySetSizes(&ds);
                break;
                
            case 0:
                printf("Exiting program.\n");
                return 0;
                
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}


