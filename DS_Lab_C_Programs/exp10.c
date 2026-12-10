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

int isEmpty()
{
    return front == NULL;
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
    if (isEmpty())
        front = n;
    else
        rear->next = n;
    rear = n;
    rear->next = front;
    printf("%d enqueued\n", val);
}

void dequeue()
{
    if (isEmpty())
    {
        printf("Queue is empty\n");
        return;
    }
    struct Node *t = front;
    printf("%d dequeued\n", t->data);
    if (front == rear)
        front = rear = NULL;
    else
    {
        front = front->next;
        rear->next = front;
    }
    free(t);
}

void peek()
{
    if (isEmpty())
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", front->data);
}

void display()
{
    if (isEmpty())
    {
        printf("Queue is empty\n");
        return;
    }
    struct Node *t = front;
    printf("Queue (front to rear): ");
    do
    {
        printf("%d ", t->data);
        t = t->next;
    } while (t != front);
    printf("\n");
}

int main()
{
    int ch;
    for (;;)
    {
        ch = ask("\n1.Enqueue 2.Dequeue 3.Peek 4.Display 5.IsEmpty 6.Exit\nChoice: ");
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
            while (!isEmpty())
                dequeue();
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
