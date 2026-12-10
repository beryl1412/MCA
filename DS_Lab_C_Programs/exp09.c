#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;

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

int ask(const char *msg)
{
    int x;
    do
        printf("%s", msg);
    while (!readInt(&x));
    return x;
}

int isEmpty()
{
    return front == -1;
}

int isFull()
{
    return (rear + 1) % MAX == front;
}

void enqueue(int val)
{
    if (isFull())
    {
        printf("Queue is full\n");
        return;
    }
    if (isEmpty())
        front = 0;
    rear = (rear + 1) % MAX;
    queue[rear] = val;
    printf("%d enqueued\n", val);
}

void dequeue()
{
    if (isEmpty())
    {
        printf("Queue is empty\n");
        return;
    }
    printf("%d dequeued\n", queue[front]);
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}

void peek()
{
    if (isEmpty())
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", queue[front]);
}

void display()
{
    if (isEmpty())
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue (front to rear): ");
    for (int i = front;; i = (i + 1) % MAX)
    {
        printf("%d ", queue[i]);
        if (i == rear)
            break;
    }
    printf("\n");
}

int main()
{
    int ch;
    for (;;)
    {
        ch = ask("\n1.Enqueue 2.Dequeue 3.Peek 4.Display 5.IsEmpty 6.IsFull 7.Exit\nChoice: ");
        switch (ch)
        {
        case 1:
            enqueue(ask("Value: "));
            break;
        case 2:
            dequeue();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf(isEmpty() ? "Queue is empty\n" : "Queue is not empty\n");
            break;
        case 6:
            printf(isFull() ? "Queue is full\n" : "Queue is not full\n");
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
