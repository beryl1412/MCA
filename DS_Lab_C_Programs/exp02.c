#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};
struct Node *top = NULL;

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

void push(int val)
{
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }
    n->data = val;
    n->next = top;
    top = n;
    printf("%d pushed\n", val);
}

void pop()
{
    if (!top)
    {
        printf("Stack Underflow\n");
        return;
    }
    struct Node *t = top;
    top = top->next;
    printf("%d popped\n", t->data);
    free(t);
}

void peek()
{
    if (!top)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", top->data);
}

void display()
{
    if (!top)
    {
        printf("Stack is empty\n");
        return;
    }
    struct Node *t = top;
    printf("Stack (top to bottom): ");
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
    struct Node *t = top;
    while (t)
    {
        c++;
        t = t->next;
    }
    return c;
}

int main()
{
    int ch;
    for (;;)
    {
        ch = ask("\n1.Push 2.Pop 3.Peek 4.Display 5.Count 6.IsEmpty 7.Exit\nChoice: ");
        switch (ch)
        {
        case 1:
            push(ask("Value: "));
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Count = %d\n", count());
            break;
        case 6:
            printf(top == NULL ? "Stack is empty\n" : "Stack is not empty\n");
            break;
        case 7:
            while (top)
                pop();
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
