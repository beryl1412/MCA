#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};
struct Node *front = NULL, *rear = NULL;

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

void enqueue(int val)
{
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    n->data = val;
    n->next = NULL;
    if (!rear)
        front = rear = n;
    else
    {
        rear->next = n;
        rear = n;
    }
    printf("%d enqueued\n", val);
}

void dequeue()
{
    if (!front)
    {
        printf("Queue is empty\n");
        return;
    }
    struct Node *t = front;
    front = front->next;
    if (!front)
        rear = NULL;
    printf("%d dequeued\n", t->data);
    free(t);
}

void peek()
{
    if (!front)
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", front->data);
}

void display()
{
    if (!front)
    {
        printf("Queue is empty\n");
        return;
    }
    struct Node *t = front;
    printf("Queue (front to rear): ");
    while (t)
    {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int count()
{
    int c = 0;
    struct Node *t = front;
    while (t)
    {
        c++;
        t = t->next;
    }
    return c;
}

int isEmpty()
{
    return front == NULL;
}

int main()
{
    int ch;
    for (;;)
    {
        ch = ask("\n1.Enqueue 2.Dequeue 3.Peek 4.IsEmpty 5.Display 6.Count 7.Exit\nChoice: ");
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
            printf(isEmpty() ? "Queue is empty\n" : "Queue is not empty\n");
            break;
        case 5:
            display();
            break;
        case 6:
            printf("Count = %d\n", count());
            break;
        case 7:
            while (front)
                dequeue();
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
