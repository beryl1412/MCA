#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct BNode
{
    int key;
    int degree;
    struct BNode *parent, *child, *sibling;
} BNode;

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

BNode *newNode(int key)
{
    BNode *n = (BNode *)malloc(sizeof(BNode));
    if (n == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    n->key = key;
    n->degree = 0;
    n->parent = n->child = n->sibling = NULL;
    return n;
}

BNode *mergeRootLists(BNode *a, BNode *b)
{
    BNode dummy;
    BNode *tail = &dummy;
    dummy.sibling = NULL;
    while (a != NULL && b != NULL)
    {
        if (a->degree <= b->degree)
        {
            tail->sibling = a;
            a = a->sibling;
        }
        else
        {
            tail->sibling = b;
            b = b->sibling;
        }
        tail = tail->sibling;
    }
    tail->sibling = (a != NULL) ? a : b;
    return dummy.sibling;
}

void linkTrees(BNode *y, BNode *z)
{
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

BNode *heapUnion(BNode *h1, BNode *h2)
{
    BNode *head = mergeRootLists(h1, h2);
    if (head == NULL)
        return NULL;

    BNode *prev = NULL, *x = head, *next = x->sibling;
    while (next != NULL)
    {
        if (x->degree != next->degree ||
            (next->sibling != NULL && next->sibling->degree == x->degree))
        {
            prev = x;
            x = next;
        }
        else if (x->key <= next->key)
        {
            x->sibling = next->sibling;
            linkTrees(next, x);
        }
        else
        {
            if (prev == NULL)
                head = next;
            else
                prev->sibling = next;
            linkTrees(x, next);
            x = next;
        }
        next = x->sibling;
    }
    return head;
}

BNode *insertKey(BNode *heap, int key)
{
    return heapUnion(heap, newNode(key));
}

BNode *findMin(BNode *heap)
{
    BNode *minNode = heap;
    for (BNode *cur = heap; cur != NULL; cur = cur->sibling)
        if (cur->key < minNode->key)
            minNode = cur;
    return minNode;
}

BNode *extractMin(BNode *heap, int *out)
{
    BNode *minNode = heap, *minPrev = NULL, *prev = NULL;
    for (BNode *cur = heap; cur != NULL; prev = cur, cur = cur->sibling)
    {
        if (cur->key < minNode->key)
        {
            minNode = cur;
            minPrev = prev;
        }
    }
    if (minPrev != NULL)
        minPrev->sibling = minNode->sibling;
    else
        heap = minNode->sibling;

    BNode *rev = NULL, *c = minNode->child;
    while (c != NULL)
    {
        BNode *nx = c->sibling;
        c->sibling = rev;
        c->parent = NULL;
        rev = c;
        c = nx;
    }
    *out = minNode->key;
    free(minNode);
    return heapUnion(heap, rev);
}

BNode *findNode(BNode *heap, int key)
{
    for (BNode *cur = heap; cur != NULL; cur = cur->sibling)
    {
        if (cur->key == key)
            return cur;
        BNode *r = findNode(cur->child, key);
        if (r != NULL)
            return r;
    }
    return NULL;
}

void decreaseNode(BNode *node, int newKey)
{
    node->key = newKey;
    while (node->parent != NULL && node->key < node->parent->key)
    {
        int t = node->key;
        node->key = node->parent->key;
        node->parent->key = t;
        node = node->parent;
    }
}

void printTree(BNode *node, int depth)
{
    for (; node != NULL; node = node->sibling)
    {
        for (int i = 0; i < depth; i++)
            printf("    ");
        printf("%s%d\n", depth == 0 ? "" : "|-- ", node->key);
        printTree(node->child, depth + 1);
    }
}

void displayHeap(const char *name, BNode *heap)
{
    if (heap == NULL)
    {
        printf("%s is empty.\n", name);
        return;
    }
    printf("\n%s root list: ", name);
    for (BNode *r = heap; r != NULL; r = r->sibling)
        printf("B%d(%d)%s", r->degree, r->key, r->sibling ? " -> " : "\n");

    for (BNode *r = heap; r != NULL; r = r->sibling)
    {
        printf("\nBinomial tree B%d (root %d):\n", r->degree, r->key);
        printf("%d\n", r->key);
        printTree(r->child, 1);
    }
}

void freeHeap(BNode *h)
{
    while (h != NULL)
    {
        BNode *next = h->sibling;
        freeHeap(h->child);
        free(h);
        h = next;
    }
}

void insertMany(BNode **heap, const char *name)
{
    int n, v;
    printf("How many elements to insert into %s? ", name);
    if (!readInt(&n) || n < 1)
    {
        printf("Invalid count.\n");
        return;
    }
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
    {
        if (!readInt(&v))
        {
            i--;
            continue;
        }
        if (v == INT_MIN)
        {
            printf("Value %d is reserved and was skipped.\n", v);
            continue;
        }
        *heap = insertKey(*heap, v);
    }
    printf("Inserted into %s.\n", name);
}

void doExtractMin(BNode **heap)
{
    if (*heap == NULL)
    {
        printf("Heap is empty.\n");
        return;
    }
    int k;
    *heap = extractMin(*heap, &k);
    printf("Extracted minimum element: %d\n", k);
}

void doDecreaseKey(BNode *heap)
{
    int oldK, newK;
    printf("Enter the existing key to decrease: ");
    if (!readInt(&oldK))
        return;
    BNode *n = findNode(heap, oldK);
    if (n == NULL)
    {
        printf("Key %d not found in the heap.\n", oldK);
        return;
    }
    printf("Enter the new (smaller) key: ");
    if (!readInt(&newK))
        return;
    if (newK == INT_MIN)
    {
        printf("Value %d is reserved.\n", newK);
        return;
    }
    if (newK > oldK)
    {
        printf("Error: new key %d is greater than current key %d.\n", newK, oldK);
        return;
    }
    decreaseNode(n, newK);
    printf("Key %d decreased to %d.\n", oldK, newK);
}

BNode *doDelete(BNode *heap)
{
    int k, dummy;
    printf("Enter the element to delete: ");
    if (!readInt(&k))
        return heap;
    BNode *n = findNode(heap, k);
    if (n == NULL)
    {
        printf("Element %d not found in the heap.\n", k);
        return heap;
    }
    decreaseNode(n, INT_MIN);
    heap = extractMin(heap, &dummy);
    printf("Element %d deleted.\n", k);
    return heap;
}

int main(void)
{
    BNode *heapA = NULL, *heapB = NULL;
    int choice;

    do
    {
        printf("\n========= BINOMIAL HEAP =========\n");
        printf("1.  Create empty heaps (A and B)\n");
        printf("2.  Insert elements into Heap A\n");
        printf("3.  Insert elements into Heap B\n");
        printf("4.  Display Heap A (root list and trees)\n");
        printf("5.  Display Heap B\n");
        printf("6.  Find minimum of Heap A\n");
        printf("7.  Merge Heap B into Heap A\n");
        printf("8.  Extract minimum from Heap A\n");
        printf("9.  Decrease a key in Heap A\n");
        printf("10. Delete an element from Heap A\n");
        printf("0.  Exit\n");
        printf("=================================\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
        {
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            freeHeap(heapA);
            freeHeap(heapB);
            heapA = heapB = NULL;
            printf("Empty Binomial Heaps A and B created.\n");
            break;
        case 2:
            insertMany(&heapA, "Heap A");
            break;
        case 3:
            insertMany(&heapB, "Heap B");
            break;
        case 4:
            displayHeap("Heap A", heapA);
            break;
        case 5:
            displayHeap("Heap B", heapB);
            break;
        case 6:
            if (heapA == NULL)
                printf("Heap A is empty.\n");
            else
                printf("Minimum element of Heap A = %d\n", findMin(heapA)->key);
            break;
        case 7:
            heapA = heapUnion(heapA, heapB);
            heapB = NULL;
            printf("Heap B merged into Heap A (Heap B is now empty).\n");
            break;
        case 8:
            doExtractMin(&heapA);
            break;
        case 9:
            doDecreaseKey(heapA);
            break;
        case 10:
            heapA = doDelete(heapA);
            break;
        case 0:
            freeHeap(heapA);
            freeHeap(heapB);
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
