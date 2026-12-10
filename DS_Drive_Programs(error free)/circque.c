#include <stdio.h>
#define MAX 10
int que[MAX], front=-1, rear=-1;
void enqueue(void) {
    int value;
    if ((rear+1)%MAX==front) { puts("Queue is full"); return; }
    printf("Enter value: "); if (scanf("%d",&value)!=1) return;
    if (front==-1) front=rear=0; else rear=(rear+1)%MAX;
    que[rear]=value;
}
void dequeue(void) {
    if(front==-1) { puts("Queue is empty"); return; }
    printf("Value %d deleted\n",que[front]);
    if(front==rear) front=rear=-1; else front=(front+1)%MAX;
}
void display(void) {
    if(front==-1) { puts("Queue is empty"); return; }
    printf("Queue elements: "); int i=front;
    do { printf("%d ",que[i]); i=(i+1)%MAX; } while(i!=(rear+1)%MAX);
    putchar('\n');
}
int main(void) {
    int choice;
    for(;;) {
        printf("1) enqueue\n2) dequeue\n3) display\n4) exit\nEnter choice: ");
        if(scanf("%d",&choice)!=1) return 0;
        switch(choice) { case 1: enqueue(); break; case 2: dequeue(); break; case 3: display(); break; case 4: return 0; default: puts("Wrong choice"); }
    }
}
