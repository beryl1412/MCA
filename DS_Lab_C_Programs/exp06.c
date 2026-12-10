#include <stdio.h>
#include <stdlib.h>
#define MAX 50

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

int isSorted(int *a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return 0;
    return 1;
}

int readSorted(const char *name, int *a)
{
    int n, i;
    char msg[60];
    sprintf(msg, "Size of %s (1-%d): ", name, MAX);
    do
        n = ask(msg);
    while (n < 1 || n > MAX);
    for (;;)
    {
        printf("Enter %d elements of %s in ascending order:\n", n, name);
        for (i = 0; i < n; i++)
            a[i] = ask("");
        if (isSorted(a, n))
            break;
        printf("Array is not sorted in ascending order. Enter again.\n");
    }
    return n;
}

void show(const char *name, int *a, int n)
{
    printf("%s : ", name);
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

int main()
{
    int a[MAX], b[MAX], c[2 * MAX];
    int n1, n2, i = 0, j = 0, k = 0;

    n1 = readSorted("first array", a);
    n2 = readSorted("second array", b);

    while (i < n1 && j < n2)
    {
        if (a[i] <= b[j])
            c[k++] = a[i++];
        else
            c[k++] = b[j++];
    }
    while (i < n1)
        c[k++] = a[i++];
    while (j < n2)
        c[k++] = b[j++];

    printf("\n");
    show("First array ", a, n1);
    show("Second array", b, n2);
    show("Merged array", c, k);
    return 0;
}
