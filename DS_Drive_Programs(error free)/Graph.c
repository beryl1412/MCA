#include<stdio.h>
#include<stdlib.h>
#define MAX 100

int adj[MAX][MAX];
int visited[MAX];
int V;

int queue[MAX];
int front = -1,rear = -1;

void enque(int value)
{
  if(rear == MAX-1)
  { return; }
  if(front == -1)
  { front = 0;  }
  rear++;
  queue[rear] = value;
  
}

int deque()
{
  if(front == -1 || front>rear)
  { return -1;  }
  int value = queue[front];
  front++;
  return value;
}

int isQueEmpty()
{
  return (front == -1 || front>rear);
}

int stack[MAX];
int top = -1;

void push(int value)
{
  if(top == MAX-1)
  { return; }
  stack[++top] = value;
}

int pop()
{
  if(top == -1)
  { return -1; }
  return stack[top--];
}

int isStackEmpty()
{
  return(top == -1);
}



void dfsRec(int vertex)
{
  visited[vertex] = 1;
  printf("%d",vertex);
  for(int i=0; i<V; i++)
  {
    if(adj[vertex][i]==1 && !visited[i])
    {  dfsRec(i); }
  }
}

void dfsIter(int startVer)
{
  for(int i=0;i<V;i++) visited[i]=0;
  top=-1;
  visited[startVer]=1;
  push(startVer);
  printf("Iterative DFS:");
  while(!isStackEmpty()) {
    int current=pop();
    printf("%d",current);
    for(int i=V-1;i>=0;i--) {
      if(adj[current][i]==1 && !visited[i]) { visited[i]=1; push(i); }
    }
  }
  printf("\n");
}
void bfs(int startVer)
{
  for(int i = 0; i < V; i++)
  {  visited[i] = 0; }
  front = -1;rear = -1;
  visited[startVer] = 1;
  enque(startVer);
  printf("BFS Traversal:");
  while(!isQueEmpty())
  { 
    int current = deque();
    printf("%d",current);
    for(int i = 0; i < V; i++)
    {
       if(adj[current][i] == 1 && !visited[i])
       { 
          visited[i] = 1;
          enque(i);  
       }      
    }
  }
  printf("\n");
}

void topoSort()
{
  int inDegree[MAX] = {0};
  
  for(int i = 0; i < V; i++)
  {
    for(int j = 0; j < V; j++)
    {
      if(adj[i][j]==1)
      { inDegree[j]++;  }
    }
  }
  
  front = -1;rear = -1;
  for(int i = 0; i < V; i++)
  {
      if(inDegree[i] == 0)
      {  enque(i); }      
  }
  int countVisited = 0;
  int topOrder[MAX];
  while(!isQueEmpty())
  { 
    int current = deque();
    topOrder[countVisited++] = current;
    for(int i = 0; i < V; i++)
    {
       if(adj[current][i] == 1)
       { 
          inDegree[i]--;
          if(inDegree[i] == 0)
          {  enque(i); }   
       }      
    }
  }
  if(countVisited!=V)
  { printf("\n[ERROR]Graph is Cyclic.\n");  }
  else
  {
    printf("Topological sort:");
    for(int i = 0; i < V; i++)
    { printf("%d",topOrder[i]);  }
    printf("\n");
  }
}

int main()
{
    int choice,startVertex;
    
    printf("Enter the number of vertices:");
    if(scanf("%d",&V)!=1 || V<1 || V>MAX) { printf("Invalid vertex count.\n"); return 1; }
    printf("Enter the adjacency matrix(0 for no edge,1 for edge):\n");
    printf("Note: for Directed Graph,adj[i][j] = 1 means an edge from i to j.\n");
    for(int i = 0; i < V; i++)
    { for(int j = 0; j < V; j++)
      { scanf("%d",&adj[i][j]);  }
    }
    while(1)
    {
      printf("--------------Menu--------------\n");
      printf("1.DFS(Recursive)\t2.DFS(Iterative)\t3.BFS(Queue)\t4.Topological Sort\t5.Exit\nEnter your Choice:");
      scanf("%d",&choice);
      switch(choice)
      {
        case 1:
            printf("Enter the starting vertex:");
            scanf("%d",&startVertex);
            if(startVertex >= 0 && startVertex < V)
            {
              for(int i = 0; i < V; i++)
              { visited[i] = 0;  }
              printf("Recursive DFS:");
              dfsRec(startVertex);
              printf("\n");
            }
            else
            { printf("Invalid vertex\n");  }
            break;
        case 2:
            printf("Enter the starting vertex:");
            scanf("%d",&startVertex);
            if(startVertex >= 0 && startVertex < V)
            { dfsIter(startVertex); }
            else
            { printf("Invalid vertex\n");  }
            break;
        case 3:
            printf("Enter the starting vertex:");
            scanf("%d",&startVertex);
            if(startVertex >= 0 && startVertex < V)
            { bfs(startVertex); }
            else
            { printf("Invalid vertex\n");  }
            break;
        case 4:
            topoSort();
            break;
        case 5:
            printf("Exciting program....\n");
            return 0;
        default:
            printf("Invalid Choice\n");
      }
    }
    
}



