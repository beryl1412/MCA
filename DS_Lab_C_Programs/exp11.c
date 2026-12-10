#include<stdio.h>
#define M 100
int U;
int s[2][M];
int t[M];
int rd(char *msg)
{
    int x;
    printf("%s", msg);
    if (scanf("%d", &x) == 1)
        return x;
    return -1;
}
void show(char *name, int *a)
{
    int i;
    printf("%s bit string: ", name);
    for (i = 0; i < U; i++)
        printf("%d", a[i]);
    printf("\n%s set       : { ", name);
    for (i = 0; i < U; i++)
    {
        if (a[i])
            printf("%d ", i);
    }
    printf("}\n");
}
int main()
{
    int c, k, x, i, n, ok;
    int *A = s[0], *B = s[1];
    U = rd("Universal set size (elements 0 to n-1, max 100): ");
    if (U < 1 || U > M)
    {
        printf("Invalid size\n");
        return 1;
    }
    for (;;)
    {
        printf("\n1.Create 2.Insert 3.Delete 4.Search 5.Display 6.Cardinality 7.Complement\n"
               "8.Union 9.Intersection 10.A-B 11.B-A 12.Equal 13.A subset of B 14.B subset of A 0.Exit\n");
        c = rd("Choice: ");
        if (c < 1)
            return 0;
        if (c <= 7)
        {
            k = rd("Set (0=A,1=B): ");
            if (k < 0 || k > 1)
            {
                printf("Invalid set\n");
                continue;
            }
        }
        if (c >= 2 && c <= 4)
        {
            x = rd("Element: ");
            if (x < 0 || x >= U)
            {
                printf("Out of range\n");
                continue;
            }
        }
        switch (c)
        {
        case 1:
            for (i = 0; i < U; i++)
                s[k][i] = 0;
            n = rd("Number of elements: ");
            while (n-- > 0)
            {
                x = rd("Element: ");
                if (x < 0 || x >= U)
                    printf("Out of range\n");
                else
                    s[k][x] = 1;
            }
            break;
        case 2:
            if (s[k][x])
                printf("Already present\n");
            else
                printf("Inserted\n");
            s[k][x] = 1;
            break;
        case 3:
            if (s[k][x])
                printf("Deleted\n");
            else
                printf("Not present\n");
            s[k][x] = 0;
            break;
        case 4:
            if (s[k][x])
                printf("%d FOUND\n", x);
            else
                printf("%d NOT FOUND\n", x);
            break;
        case 5:
            if (k == 0)
                show("A", s[k]);
            else
                show("B", s[k]);
            break;
        case 6:
            n = 0;
            for (i = 0; i < U; i++)
                n = n + s[k][i];
            printf("Cardinality = %d\n", n);
            break;
        case 7:
            for (i = 0; i < U; i++)
                t[i] = !s[k][i];
            show("Complement", t);
            break;
        case 8:
            for (i = 0; i < U; i++)
                t[i] = A[i] | B[i];
            show("Result", t);
            break;
        case 9:
            for (i = 0; i < U; i++)
                t[i] = A[i] & B[i];
            show("Result", t);
            break;
        case 10:
            for (i = 0; i < U; i++)
                t[i] = A[i] & !B[i];
            show("Result", t);
            break;
        case 11:
            for (i = 0; i < U; i++)
                t[i] = B[i] & !A[i];
            show("Result", t);
            break;
        case 12:
            ok = 1;
            for (i = 0; i < U; i++)
            {
                if (A[i] != B[i])
                    ok = 0;
            }
            printf("A = B ? %s\n", ok ? "YES" : "NO");
            break;
        case 13:
            ok = 1;
            for (i = 0; i < U; i++)
            {
                if (A[i] > B[i])
                    ok = 0;
            }
            printf("A subset of B ? %s\n", ok ? "YES" : "NO");
            break;
        case 14:
            ok = 1;
            for (i = 0; i < U; i++)
            {
                if (B[i] > A[i])
                    ok = 0;
            }
            printf("B subset of A ? %s\n", ok ? "YES" : "NO");
            break;
        default:
            printf("Invalid choice\n");
        }
    }
}
