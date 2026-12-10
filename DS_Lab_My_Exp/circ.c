#include <stdio.h>
#define N 5                 /* capacity of the circular queue */

int q[N], front = 0, count = 0;

void add(int x)
{
    if (count == N) { printf("Queue is full\n"); return; }
    q[(front + count) % N] = x;   /* rear position wraps around */
    count++;
}

void del(void)
{
    if (count == 0) { printf("Queue is empty\n"); return; }
    printf("Deleted %d\n", q[front]);
    front = (front + 1) % N;
    count--;
}

void search(int x)
{
    int i;
    for (i = 0; i < count; i++)
        if (q[(front + i) % N] == x) {
            printf("Found at position %d (array index %d)\n",
                   i + 1, (front + i) % N);
            return;
        }
    printf("%d not found\n", x);
}

void display(void)
{
    int i;
    if (count == 0) { printf("Queue is empty\n"); return; }
    for (i = 0; i < count; i++) printf("%d ", q[(front + i) % N]);
    printf("\n");
}

int main(void)
{
    int ch, x;
    do {
        printf("\n1.Add 2.Delete 3.Search 4.Display 0.Exit\n Choice: ");
        scanf("%d", &ch);
        switch (ch) {
        case 1: printf("Value: "); scanf("%d", &x); add(x); break;
        case 2: del(); break;
        case 3: printf("Value: "); scanf("%d", &x); search(x); break;
        case 4: display(); break;
        }
    } while (ch != 0);
    return 0;
}
