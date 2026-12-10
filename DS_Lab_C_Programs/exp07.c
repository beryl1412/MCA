#include <stdio.h>
#include <stdlib.h>
#define MAX 50

typedef struct
{
    int a[2 * MAX];
    int n;
} Set;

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

void init(Set *s)
{
    s->n = 0;
}

int contains(Set *s, int x)
{
    for (int i = 0; i < s->n; i++)
        if (s->a[i] == x)
            return 1;
    return 0;
}

void insert(Set *s, int x)
{
    if (contains(s, x))
    {
        printf("%d already present. Duplicate not allowed.\n", x);
        return;
    }
    if (s->n == MAX)
    {
        printf("Set is full\n");
        return;
    }
    s->a[s->n++] = x;
    printf("%d inserted\n", x);
}

void deleteElem(Set *s, int x)
{
    for (int i = 0; i < s->n; i++)
        if (s->a[i] == x)
        {
            for (int j = i; j < s->n - 1; j++)
                s->a[j] = s->a[j + 1];
            s->n--;
            printf("%d deleted\n", x);
            return;
        }
    printf("%d not found\n", x);
}

void search(Set *s, int x)
{
    printf(contains(s, x) ? "%d FOUND\n" : "%d NOT FOUND\n", x);
}

void display(const char *name, Set *s)
{
    printf("%s = { ", name);
    for (int i = 0; i < s->n; i++)
        printf("%d ", s->a[i]);
    printf("}\n");
}

int cardinality(Set *s)
{
    return s->n;
}

Set setUnion(Set *A, Set *B)
{
    Set C;
    init(&C);
    for (int i = 0; i < A->n; i++)
        C.a[C.n++] = A->a[i];
    for (int i = 0; i < B->n; i++)
        if (!contains(A, B->a[i]))
            C.a[C.n++] = B->a[i];
    return C;
}

Set intersection(Set *A, Set *B)
{
    Set C;
    init(&C);
    for (int i = 0; i < A->n; i++)
        if (contains(B, A->a[i]))
            C.a[C.n++] = A->a[i];
    return C;
}

Set difference(Set *A, Set *B)
{
    Set C;
    init(&C);
    for (int i = 0; i < A->n; i++)
        if (!contains(B, A->a[i]))
            C.a[C.n++] = A->a[i];
    return C;
}

int isSubset(Set *A, Set *B)
{
    for (int i = 0; i < A->n; i++)
        if (!contains(B, A->a[i]))
            return 0;
    return 1;
}

int isEqual(Set *A, Set *B)
{
    return A->n == B->n && isSubset(A, B);
}

void create(Set *s)
{
    int n, i;
    init(s);
    do
        n = ask("Number of elements: ");
    while (n < 0);
    for (i = 0; i < n; i++)
        insert(s, ask("Element: "));
}

int main()
{
    Set sets[2], C;
    Set *A = &sets[0], *B = &sets[1];
    int ch, k = 0;
    init(A);
    init(B);

    for (;;)
    {
        ch = ask("\n1.Create 2.Insert 3.Delete 4.Search 5.Display 6.Cardinality\n"
                 "7.Union 8.Intersection 9.A-B 10.B-A 11.Equal 12.A subset of B 13.B subset of A 0.Exit\nChoice: ");
        if (ch == 0)
            return 0;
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
            create(&sets[k]);
            break;
        case 2:
            insert(&sets[k], ask("Element: "));
            break;
        case 3:
            deleteElem(&sets[k], ask("Element: "));
            break;
        case 4:
            search(&sets[k], ask("Element: "));
            break;
        case 5:
            display(k == 0 ? "A" : "B", &sets[k]);
            break;
        case 6:
            printf("Cardinality of %c = %d\n", k == 0 ? 'A' : 'B', cardinality(&sets[k]));
            break;
        case 7:
            C = setUnion(A, B);
            display("A U B", &C);
            break;
        case 8:
            C = intersection(A, B);
            display("A n B", &C);
            break;
        case 9:
            C = difference(A, B);
            display("A - B", &C);
            break;
        case 10:
            C = difference(B, A);
            display("B - A", &C);
            break;
        case 11:
            printf(isEqual(A, B) ? "A and B are equal\n" : "A and B are not equal\n");
            break;
        case 12:
            printf(isSubset(A, B) ? "A is a subset of B\n" : "A is not a subset of B\n");
            break;
        case 13:
            printf(isSubset(B, A) ? "B is a subset of A\n" : "B is not a subset of A\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    }
}
