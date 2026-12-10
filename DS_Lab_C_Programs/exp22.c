#include <stdio.h>
#include <stdlib.h>

typedef struct BTNode
{
    int *keys;
    struct BTNode **child;
    int n;
    int leaf;
} BTNode;

int T = 0;
BTNode *root = NULL;
int nodeCount = 0;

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

BTNode *newNode(int leaf)
{
    BTNode *x = (BTNode *)malloc(sizeof(BTNode));
    if (x == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    x->keys = (int *)malloc((2 * T - 1) * sizeof(int));
    x->child = (BTNode **)malloc(2 * T * sizeof(BTNode *));
    if (x->keys == NULL || x->child == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    x->n = 0;
    x->leaf = leaf;
    for (int i = 0; i < 2 * T; i++)
        x->child[i] = NULL;
    nodeCount++;
    return x;
}

void freeNode(BTNode *x)
{
    free(x->keys);
    free(x->child);
    free(x);
    nodeCount--;
}

void freeTree(BTNode *x)
{
    if (x == NULL)
        return;
    if (!x->leaf)
        for (int i = 0; i <= x->n; i++)
            freeTree(x->child[i]);
    freeNode(x);
}

int searchKey(BTNode *x, int k, int level, int *foundLevel)
{
    if (x == NULL)
        return 0;
    int i = 0;
    while (i < x->n && k > x->keys[i])
        i++;
    if (i < x->n && x->keys[i] == k)
    {
        *foundLevel = level;
        return 1;
    }
    if (x->leaf)
        return 0;
    return searchKey(x->child[i], k, level + 1, foundLevel);
}

void splitChild(BTNode *x, int i)
{
    BTNode *y = x->child[i];
    BTNode *z = newNode(y->leaf);
    z->n = T - 1;

    for (int j = 0; j < T - 1; j++)
        z->keys[j] = y->keys[j + T];
    if (!y->leaf)
        for (int j = 0; j < T; j++)
            z->child[j] = y->child[j + T];
    y->n = T - 1;

    for (int j = x->n; j >= i + 1; j--)
        x->child[j + 1] = x->child[j];
    x->child[i + 1] = z;
    for (int j = x->n - 1; j >= i; j--)
        x->keys[j + 1] = x->keys[j];
    x->keys[i] = y->keys[T - 1];
    x->n++;

    printf("  [Split] full node split; median key %d moved up.\n", x->keys[i]);
}

void insertNonFull(BTNode *x, int k)
{
    int i = x->n - 1;
    if (x->leaf)
    {
        while (i >= 0 && x->keys[i] > k)
        {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n++;
    }
    else
    {
        while (i >= 0 && x->keys[i] > k)
            i--;
        i++;
        if (x->child[i]->n == 2 * T - 1)
        {
            splitChild(x, i);
            if (k > x->keys[i])
                i++;
        }
        insertNonFull(x->child[i], k);
    }
}

int insertKey(int k)
{
    int lvl;
    if (searchKey(root, k, 1, &lvl))
    {
        printf("Key %d already exists. Duplicate not inserted.\n", k);
        return 0;
    }
    if (root == NULL)
    {
        root = newNode(1);
        root->keys[0] = k;
        root->n = 1;
        return 1;
    }
    if (root->n == 2 * T - 1)
    {
        BTNode *s = newNode(0);
        s->child[0] = root;
        root = s;
        printf("  [Split] root is full; tree grows in height.\n");
        splitChild(s, 0);
        int i = (s->keys[0] < k) ? 1 : 0;
        insertNonFull(s->child[i], k);
    }
    else
        insertNonFull(root, k);
    return 1;
}

int findKeyIndex(BTNode *x, int k)
{
    int idx = 0;
    while (idx < x->n && x->keys[idx] < k)
        idx++;
    return idx;
}

int getPred(BTNode *x, int idx)
{
    BTNode *cur = x->child[idx];
    while (!cur->leaf)
        cur = cur->child[cur->n];
    return cur->keys[cur->n - 1];
}

int getSucc(BTNode *x, int idx)
{
    BTNode *cur = x->child[idx + 1];
    while (!cur->leaf)
        cur = cur->child[0];
    return cur->keys[0];
}

void borrowFromPrev(BTNode *x, int idx)
{
    BTNode *c = x->child[idx];
    BTNode *s = x->child[idx - 1];

    for (int i = c->n - 1; i >= 0; i--)
        c->keys[i + 1] = c->keys[i];
    if (!c->leaf)
        for (int i = c->n; i >= 0; i--)
            c->child[i + 1] = c->child[i];

    c->keys[0] = x->keys[idx - 1];
    if (!c->leaf)
        c->child[0] = s->child[s->n];
    x->keys[idx - 1] = s->keys[s->n - 1];
    c->n++;
    s->n--;
    printf("  [Borrow] took a key from the LEFT sibling (key %d moved up).\n", x->keys[idx - 1]);
}

void borrowFromNext(BTNode *x, int idx)
{
    BTNode *c = x->child[idx];
    BTNode *s = x->child[idx + 1];

    c->keys[c->n] = x->keys[idx];
    if (!c->leaf)
        c->child[c->n + 1] = s->child[0];
    x->keys[idx] = s->keys[0];

    for (int i = 1; i < s->n; i++)
        s->keys[i - 1] = s->keys[i];
    if (!s->leaf)
        for (int i = 1; i <= s->n; i++)
            s->child[i - 1] = s->child[i];
    c->n++;
    s->n--;
    printf("  [Borrow] took a key from the RIGHT sibling (key %d moved up).\n", x->keys[idx]);
}

void mergeNodes(BTNode *x, int idx)
{
    BTNode *c = x->child[idx];
    BTNode *s = x->child[idx + 1];

    printf("  [Merge] merging sibling nodes around parent key %d.\n", x->keys[idx]);
    c->keys[T - 1] = x->keys[idx];
    for (int i = 0; i < s->n; i++)
        c->keys[i + T] = s->keys[i];
    if (!c->leaf)
        for (int i = 0; i <= s->n; i++)
            c->child[i + T] = s->child[i];

    for (int i = idx + 1; i < x->n; i++)
        x->keys[i - 1] = x->keys[i];
    for (int i = idx + 2; i <= x->n; i++)
        x->child[i - 1] = x->child[i];

    c->n += s->n + 1;
    x->n--;
    freeNode(s);
}

void fill(BTNode *x, int idx)
{
    if (idx != 0 && x->child[idx - 1]->n >= T)
        borrowFromPrev(x, idx);
    else if (idx != x->n && x->child[idx + 1]->n >= T)
        borrowFromNext(x, idx);
    else
    {
        if (idx != x->n)
            mergeNodes(x, idx);
        else
            mergeNodes(x, idx - 1);
    }
}

void removeKey(BTNode *x, int k);

void removeFromLeaf(BTNode *x, int idx)
{
    for (int i = idx + 1; i < x->n; i++)
        x->keys[i - 1] = x->keys[i];
    x->n--;
}

void removeFromNonLeaf(BTNode *x, int idx)
{
    int k = x->keys[idx];
    if (x->child[idx]->n >= T)
    {
        int pred = getPred(x, idx);
        printf("  [Replace] key %d replaced by predecessor %d.\n", k, pred);
        x->keys[idx] = pred;
        removeKey(x->child[idx], pred);
    }
    else if (x->child[idx + 1]->n >= T)
    {
        int succ = getSucc(x, idx);
        printf("  [Replace] key %d replaced by successor %d.\n", k, succ);
        x->keys[idx] = succ;
        removeKey(x->child[idx + 1], succ);
    }
    else
    {
        mergeNodes(x, idx);
        removeKey(x->child[idx], k);
    }
}

void removeKey(BTNode *x, int k)
{
    int idx = findKeyIndex(x, k);

    if (idx < x->n && x->keys[idx] == k)
    {
        if (x->leaf)
            removeFromLeaf(x, idx);
        else
            removeFromNonLeaf(x, idx);
    }
    else
    {
        if (x->leaf)
            return;
        int last = (idx == x->n);
        if (x->child[idx]->n < T)
            fill(x, idx);
        if (last && idx > x->n)
            removeKey(x->child[idx - 1], k);
        else
            removeKey(x->child[idx], k);
    }
}

int deleteKey(int k)
{
    int lvl;
    if (root == NULL || !searchKey(root, k, 1, &lvl))
    {
        printf("Key %d not found. Nothing deleted.\n", k);
        return 0;
    }
    removeKey(root, k);

    if (root->n == 0)
    {
        BTNode *tmp = root;
        if (root->leaf)
            root = NULL;
        else
        {
            root = root->child[0];
            printf("  [Shrink] root became empty; tree height decreases.\n");
        }
        freeNode(tmp);
    }
    return 1;
}

void inorder(BTNode *x)
{
    if (x == NULL)
        return;
    int i;
    for (i = 0; i < x->n; i++)
    {
        if (!x->leaf)
            inorder(x->child[i]);
        printf("%d ", x->keys[i]);
    }
    if (!x->leaf)
        inorder(x->child[i]);
}

void levelOrder(BTNode *r)
{
    if (r == NULL)
        return;
    BTNode **queue = (BTNode **)malloc(nodeCount * sizeof(BTNode *));
    int head = 0, tail = 0, level = 1;
    queue[tail++] = r;
    while (head < tail)
    {
        int count = tail - head;
        printf("  Level %d: ", level++);
        for (int c = 0; c < count; c++)
        {
            BTNode *x = queue[head++];
            printf("[");
            for (int i = 0; i < x->n; i++)
                printf("%d%s", x->keys[i], i < x->n - 1 ? " " : "");
            printf("] ");
            if (!x->leaf)
                for (int i = 0; i <= x->n; i++)
                    queue[tail++] = x->child[i];
        }
        printf("\n");
    }
    free(queue);
}

int treeHeight(void)
{
    int h = 0;
    for (BTNode *x = root; x != NULL; x = x->leaf ? NULL : x->child[0])
        h++;
    return h;
}

void displayTree(void)
{
    if (root == NULL)
    {
        printf("B-Tree is empty.\n");
        return;
    }
    printf("Inorder traversal: ");
    inorder(root);
    printf("\nLevel-order traversal:\n");
    levelOrder(root);
}

int verify(BTNode *x, int depth, int *leafDepth, long long lo, long long hi, int isRoot)
{
    if (x->n > 2 * T - 1)
        return 0;
    if (!isRoot && x->n < T - 1)
        return 0;
    if (isRoot && x->n < 1)
        return 0;
    for (int i = 0; i < x->n; i++)
    {
        if (x->keys[i] <= lo || x->keys[i] >= hi)
            return 0;
        if (i > 0 && x->keys[i] <= x->keys[i - 1])
            return 0;
    }
    if (x->leaf)
    {
        if (*leafDepth == -1)
            *leafDepth = depth;
        return *leafDepth == depth;
    }
    for (int i = 0; i <= x->n; i++)
    {
        long long l = (i == 0) ? lo : x->keys[i - 1];
        long long h = (i == x->n) ? hi : x->keys[i];
        if (!verify(x->child[i], depth + 1, leafDepth, l, h, 0))
            return 0;
    }
    return 1;
}

void checkProperties(void)
{
    if (root == NULL)
    {
        printf("  [Check] tree is empty - properties hold trivially.\n");
        return;
    }
    int leafDepth = -1;
    if (verify(root, 1, &leafDepth, -(1LL << 40), (1LL << 40), 1))
        printf("  [Check] B-Tree properties verified: OK\n");
    else
        printf("  [Check] B-Tree properties VIOLATED!\n");
}

int treeReady(void)
{
    if (T == 0)
    {
        printf("Create the B-Tree first (option 1).\n");
        return 0;
    }
    return 1;
}

void createTree(void)
{
    int t;
    printf("Enter minimum degree t (>= 2): ");
    if (!readInt(&t) || t < 2 || t > 50)
    {
        printf("Invalid minimum degree (use 2 to 50).\n");
        return;
    }
    freeTree(root);
    root = NULL;
    T = t;
    printf("Empty B-Tree created (minimum degree %d: %d to %d keys per node).\n", T, T - 1, 2 * T - 1);
}

void insertMany(void)
{
    int n, v;
    printf("How many keys to insert? ");
    if (!readInt(&n) || n < 1)
    {
        printf("Invalid count.\n");
        return;
    }
    printf("Enter %d keys: ", n);
    for (int i = 0; i < n; i++)
    {
        if (!readInt(&v))
        {
            i--;
            continue;
        }
        printf("Insert %d\n", v);
        if (insertKey(v))
            checkProperties();
    }
}

void minMax(void)
{
    if (root == NULL)
    {
        printf("B-Tree is empty.\n");
        return;
    }
    BTNode *x = root;
    while (!x->leaf)
        x = x->child[0];
    printf("Minimum key = %d\n", x->keys[0]);
    x = root;
    while (!x->leaf)
        x = x->child[x->n];
    printf("Maximum key = %d\n", x->keys[x->n - 1]);
}

int main(void)
{
    int choice, v, lvl;

    do
    {
        printf("\n============== B-TREE ==============\n");
        printf("1. Create empty B-Tree (set minimum degree)\n");
        printf("2. Insert keys\n");
        printf("3. Display (inorder and level-order)\n");
        printf("4. Search a key\n");
        printf("5. Delete a key\n");
        printf("6. Find minimum and maximum keys\n");
        printf("7. Display height and total number of nodes\n");
        printf("0. Exit\n");
        printf("====================================\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
        {
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            createTree();
            break;
        case 2:
            if (treeReady())
                insertMany();
            break;
        case 3:
            if (treeReady())
                displayTree();
            break;
        case 4:
            if (treeReady())
            {
                printf("Enter key to search: ");
                if (readInt(&v))
                {
                    if (searchKey(root, v, 1, &lvl))
                        printf("Key %d FOUND at level %d.\n", v, lvl);
                    else
                        printf("Key %d NOT FOUND.\n", v);
                }
            }
            break;
        case 5:
            if (treeReady())
            {
                printf("Enter key to delete: ");
                if (readInt(&v))
                {
                    if (deleteKey(v))
                    {
                        printf("Key %d deleted.\n", v);
                        checkProperties();
                    }
                }
            }
            break;
        case 6:
            if (treeReady())
                minMax();
            break;
        case 7:
            if (treeReady())
                printf("Height = %d levels, total nodes = %d\n", treeHeight(), nodeCount);
            break;
        case 0:
            freeTree(root);
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
