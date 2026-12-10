#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev, *next;
};
struct Node *head = NULL;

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

struct Node *createNode(int val)
{
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = val;
    n->prev = n->next = NULL;
    return n;
}

int count()
{
    int c = 0;
    struct Node *t = head;
    while (t)
    {
        c++;
        t = t->next;
    }
    return c;
}

void freeList()
{
    struct Node *t;
    while (head)
    {
        t = head;
        head = head->next;
        free(t);
    }
}

void insertBegin(int val)
{
    struct Node *n = createNode(val);
    if (head)
    {
        n->next = head;
        head->prev = n;
    }
    head = n;
}

void insertEnd(int val)
{
    struct Node *n = createNode(val), *t = head;
    if (!head)
    {
        head = n;
        return;
    }
    while (t->next)
        t = t->next;
    t->next = n;
    n->prev = t;
}

void insertPos(int val, int pos)
{
    int c = count();
    if (pos < 1 || pos > c + 1)
    {
        printf("Invalid position. Valid range is 1 to %d\n", c + 1);
        return;
    }
    if (pos == 1)
    {
        insertBegin(val);
        return;
    }
    struct Node *n = createNode(val), *t = head;
    for (int i = 1; i < pos - 1; i++)
        t = t->next;
    n->next = t->next;
    n->prev = t;
    if (t->next)
        t->next->prev = n;
    t->next = n;
}

void deleteBegin()
{
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *t = head;
    head = head->next;
    if (head)
        head->prev = NULL;
    printf("%d deleted\n", t->data);
    free(t);
}

void deleteEnd()
{
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    if (!head->next)
    {
        printf("%d deleted\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    struct Node *t = head;
    while (t->next)
        t = t->next;
    t->prev->next = NULL;
    printf("%d deleted\n", t->data);
    free(t);
}

void deletePos(int pos)
{
    int c = count();
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    if (pos < 1 || pos > c)
    {
        printf("Invalid position. Valid range is 1 to %d\n", c);
        return;
    }
    if (pos == 1)
    {
        deleteBegin();
        return;
    }
    struct Node *t = head;
    for (int i = 1; i < pos; i++)
        t = t->next;
    t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    printf("%d deleted\n", t->data);
    free(t);
}

void search(int val)
{
    struct Node *t = head;
    int pos = 1;
    while (t)
    {
        if (t->data == val)
        {
            printf("%d found at position %d\n", val, pos);
            return;
        }
        t = t->next;
        pos++;
    }
    printf("%d not found\n", val);
}

void displayForward()
{
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *t = head;
    printf("Forward : NULL <-> ");
    while (t)
    {
        printf("%d <-> ", t->data);
        t = t->next;
    }
    printf("NULL\n");
}

void displayBackward()
{
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    struct Node *t = head;
    while (t->next)
        t = t->next;
    printf("Backward: NULL <-> ");
    while (t)
    {
        printf("%d <-> ", t->data);
        t = t->prev;
    }
    printf("NULL\n");
}

void create()
{
    int n, i;
    freeList();
    n = ask("Number of nodes: ");
    for (i = 0; i < n; i++)
        insertEnd(ask("Value: "));
    printf("List created with %d node(s)\n", n > 0 ? n : 0);
}

void reverse()
{
    struct Node *t = head, *last = NULL, *tmp;
    while (t)
    {
        tmp = t->prev;
        t->prev = t->next;
        t->next = tmp;
        last = t;
        t = t->prev;
    }
    head = last;
    printf("List reversed\n");
}

void sort()
{
    if (!head)
    {
        printf("List is empty\n");
        return;
    }
    for (struct Node *i = head; i; i = i->next)
        for (struct Node *j = i->next; j; j = j->next)
            if (i->data > j->data)
            {
                int t = i->data;
                i->data = j->data;
                j->data = t;
            }
    printf("List sorted\n");
}

int main()
{
    int ch, v, p;
    for (;;)
    {
        ch = ask("\n1.Create 2.InsBegin 3.InsEnd 4.InsPos 5.DelBegin 6.DelEnd 7.DelPos\n"
                 "8.Search 9.Forward 10.Backward 11.Count 12.Reverse 13.Sort 14.Exit\nChoice: ");
        switch (ch)
        {
        case 1:
            create();
            break;
        case 2:
            insertBegin(ask("Value: "));
            break;
        case 3:
            insertEnd(ask("Value: "));
            break;
        case 4:
            v = ask("Value: ");
            p = ask("Position: ");
            insertPos(v, p);
            break;
        case 5:
            deleteBegin();
            break;
        case 6:
            deleteEnd();
            break;
        case 7:
            p = ask("Position: ");
            deletePos(p);
            break;
        case 8:
            search(ask("Value to search: "));
            break;
        case 9:
            displayForward();
            break;
        case 10:
            displayBackward();
            break;
        case 11:
            printf("Number of nodes = %d\n", count());
            break;
        case 12:
            reverse();
            break;
        case 13:
            sort();
            break;
        case 14:
            freeList();
            return 0;
        default:
            printf("Invalid choice\n");
        }
    }
}
