#include <stdio.h>
#include <limits.h>
#define MAX_VERT 100
#define INF INT_MAX
static void printMST(const int parent[], const int graph[MAX_VERT][MAX_VERT], int n) {
    int total=0; puts("Edges in the minimum spanning tree:\nEdge\tWeight");
    for(int v=0;v<n;v++) if(parent[v]!=-1) { printf("%d - %d\t%d\n",parent[v],v,graph[v][parent[v]]); total+=graph[v][parent[v]]; }
    printf("Total cost: %d\n",total);
}
static int primMST(const int graph[MAX_VERT][MAX_VERT], int n, int start) {
    int parent[MAX_VERT],key[MAX_VERT],used[MAX_VERT]={0};
    for(int i=0;i<n;i++){parent[i]=-1;key[i]=INF;} key[start]=0;
    for(int count=0;count<n;count++) {
        int min=INF,u=-1;
        for(int v=0;v<n;v++) if(!used[v]&&key[v]<min){min=key[v];u=v;}
        if(u==-1){puts("Graph is disconnected; no spanning tree exists.");return 0;}
        used[u]=1;
        for(int v=0;v<n;v++) if(!used[v]&&graph[u][v]!=INF&&graph[u][v]<key[v]){parent[v]=u;key[v]=graph[u][v];}
    }
    printMST(parent,graph,n); return 1;
}
int main(void) {
    int n,start,graph[MAX_VERT][MAX_VERT];
    printf("Enter number of vertices (1-%d): ",MAX_VERT);
    if(scanf("%d",&n)!=1||n<1||n>MAX_VERT){puts("Invalid vertex count.");return 1;}
    puts("Enter weighted adjacency matrix (0 means no edge, except diagonal):");
    for(int i=0;i<n;i++) for(int j=0;j<n;j++){if(scanf("%d",&graph[i][j])!=1){puts("Invalid matrix input.");return 1;} if(i!=j&&graph[i][j]==0)graph[i][j]=INF;}
    printf("Enter starting vertex (0-%d): ",n-1);
    if(scanf("%d",&start)!=1||start<0||start>=n){puts("Invalid starting vertex.");return 1;}
    primMST(graph,n,start); return 0;
}
