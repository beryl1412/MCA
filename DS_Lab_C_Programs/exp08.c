#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};
typedef struct Node *Set;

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

int contains(Set s, int x)
{
    while (s)
    {
        if (s->data == x)
            return 1;
        s = s->next;
    }
    return 0;
}

Set append(Set s, int x)
{
    struct Node *n = (struct Node *)malloc(sizeof(struct Node));
    if (n == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    n->data = x;
    n->next = NULL;
    if (!s)
        return n;
    struct Node *t = s;
    while (t->next)
        t = t->next;
    t->next = n;
    return s;
}

Set insert(Set s, int x)
{
    if (contains(s, x))
    {
        printf("%d already present. Duplicate not allowed.\n", x);
        return s;
    }
    printf("%d inserted\n", x);
    return append(s, x);
}

Set deleteElem(Set s, int x)
{
    if (!s)
    {
        printf("Set is empty\n");
        return s;
    }
    if (s->data == x)
    {
        struct Node *t = s;
        s = s->next;
        free(t);
        printf("%d deleted\n", x);
        return s;
    }
    struct Node *t = s;
    while (t->next && t->next->data != x)
        t = t->next;
    if (!t->next)
    {
        printf("%d not found\n", x);
        return s;
    }
    struct Node *d = t->next;
    t->next = d->next;
    free(d);
    printf("%d deleted\n", x);
    return s;
}

void search(Set s, int x)
{
    printf(contains(s, x) ? "%d FOUND\n" : "%d NOT FOUND\n", x);
}

void display(const char *name, Set s)
{
    printf("%s = { ", name);
    while (s)
    {
        printf("%d ", s->data);
        s = s->next;
    }
    printf("}\n");
}

int cardinality(Set s)
{
    int c = 0;
    while (s)
    {
        c++;
        s = s->next;
    }
    return c;
}

void freeSet(Set s)
{
    struct Node *t;
    while (s)
    {
        t = s;
        s = s->next;
        free(t);
    }
}

Set setUnion(Set A, Set B)
{
    Set C = NULL;
    for (Set t = A; t; t = t->next)
        C = append(C, t->data);
    for (Set t = B; t; t = t->next)
        if (!contains(A, t->data))
            C = append(C, t->data);
    return C;
}

Set intersection(Set A, Set B)
{
    Set C = NULL;
    for (Set t = A; t; t = t->next)
        if (contains(B, t->data))
            C = append(C, t->data);
    return C;
}

Set difference(Set A, Set B)
{
    Set C = NULL;
    for (Set t = A; t; t = t->next)
        if (!contains(B, t->data))
            C = append(C, t->data);
    return C;
}

int isSubset(Set A, Set B)
{
    for (Set t = A; t; t = t->next)
        if (!contains(B, t->data))
            return 0;
    return 1;
}

int isEqual(Set A, Set B)
{
    return cardinality(A) == cardinality(B) && isSubset(A, B);
}

Set create(Set s)
{
    int n, i;
    freeSet(s);
    s = NULL;
    do
        n = ask("Number of elements: ");
    while (n < 0);
    for (i = 0; i < n; i++)
        s = insert(s, ask("Element: "));
    return s;
}

int main()
{
    Set sets[2] = {NULL, NULL}, C;
    int ch, k = 0;

    for (;;)
    {
        ch = ask("\n1.Create 2.Insert 3.Delete 4.Search 5.Display 6.Cardinality\n"
                 "7.Union 8.Intersection 9.A-B 10.B-A 11.Equal 12.A subset of B 13.B subset of A 0.Exit\nChoice: ");
        if (ch == 0)
        {
            freeSet(sets[0]);
            freeSet(sets[1]);
            return 0;
        }
        if (ch >= 1 && ch <= 6)
        {
            k = ask("Set (0=A, 1=B): ");
            if (k < 0 || k > 1)
            {
                printf("Invalid set\n");
                continue;
            }
        }
        switch (ch)
        {
        case 1:
            sets[k] = create(sets[k]);
            break;
        case 2:
            sets[k] = insert(sets[k], ask("Element: "));
            break;
        case 3:
            sets[k] = deleteElem(sets[k], ask("Element: "));
            break;
        case 4:
            search(sets[k], ask("Element: "));
            break;
        case 5:
            display(k == 0 ? "A" : "B", sets[k]);
            break;
        case 6:
            printf("Cardinality of %c = %d\n", k == 0 ? 'A' : 'B', cardinality(sets[k]));
            break;
        case 7:
            C = setUnion(sets[0], sets[1]);
            display("A U B", C);
            freeSet(C);
            break;
        case 8:
            C = intersection(sets[0], sets[1]);
            display("A n B", C);
            freeSet(C);
            break;
        case 9:
            C = difference(sets[0], sets[1]);
            display("A - B", C);
            freeSet(C);
            break;
        case 10:
            C = difference(sets[1], sets[0]);
            display("B - A", C);
            freeSet(C);
            break;
        case 11:
            printf(isEqual(sets[0], sets[1]) ? "A and B are equal\n" : "A and B are not equal\n");
            break;
        case 12:
            printf(isSubset(sets[0], sets[1]) ? "A is a subset of B\n" : "A is not a subset of B\n");
            break;
        case 13:
            printf(isSubset(sets[1], sets[0]) ? "B is a subset of A\n" : "B is not a subset of A\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    }
}
