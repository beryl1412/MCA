#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int stack[MAX], top = -1;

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

void push(int x)
{
    if (top == MAX - 1)
        printf("Stack Overflow\n");
    else
    {
        stack[++top] = x;
        printf("%d pushed\n", x);
    }
}

void pop()
{
    if (top == -1)
        printf("Stack Underflow\n");
    else
        printf("%d popped\n", stack[top--]);
}

void peek()
{
    if (top == -1)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void display()
{
    if (top == -1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (int i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int main()
{
    int ch;
    for (;;)
    {
        ch = ask("\n1.Push 2.Pop 3.Peek 4.Display 5.IsEmpty 6.IsFull 7.Exit\nChoice: ");
        switch (ch)
        {
        case 1:
            push(ask("Enter value: "));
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
            printf(top == -1 ? "Stack is empty\n" : "Stack is not empty\n");
            break;
        case 6:
            printf(top == MAX - 1 ? "Stack is full\n" : "Stack is not full\n");
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
