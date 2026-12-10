#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define BLACK 1

typedef struct RBNode
{
    int key;
    int color;
    struct RBNode *left, *right, *parent;
} RBNode;

RBNode nilNode;
RBNode *NIL = &nilNode;
RBNode *root;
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

const char *colorName(int c) { return c == RED ? "RED" : "BLACK"; }

void initTree(void)
{
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL->parent = NIL;
    NIL->key = 0;
    root = NIL;
    nodeCount = 0;
}

void freeSubtree(RBNode *x)
{
    if (x == NIL)
        return;
    freeSubtree(x->left);
    freeSubtree(x->right);
    free(x);
}

void clearTree(void)
{
    freeSubtree(root);
    initTree();
}

void leftRotate(RBNode *x)
{
    RBNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL)
        y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
    printf("    rotate-left at %d\n", x->key);
}

void rightRotate(RBNode *x)
{
    RBNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL)
        y->right->parent = x;
    y->parent = x->parent;
    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
    printf("    rotate-right at %d\n", x->key);
}

RBNode *searchNode(int key)
{
    RBNode *cur = root;
    while (cur != NIL && cur->key != key)
        cur = (key < cur->key) ? cur->left : cur->right;
    return cur;
}

RBNode *treeMin(RBNode *x)
{
    while (x->left != NIL)
        x = x->left;
    return x;
}

RBNode *treeMax(RBNode *x)
{
    while (x->right != NIL)
        x = x->right;
    return x;
}

void insertFixup(RBNode *z)
{
    while (z->parent->color == RED)
    {
        RBNode *gp = z->parent->parent;
        if (z->parent == gp->left)
        {
            RBNode *uncle = gp->right;
            if (uncle->color == RED)
            {
                printf("    recolor: parent %d and uncle %d -> BLACK, grandparent %d -> RED\n",
                       z->parent->key, uncle->key, gp->key);
                z->parent->color = BLACK;
                uncle->color = BLACK;
                gp->color = RED;
                z = gp;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                printf("    recolor: parent %d -> BLACK, grandparent %d -> RED\n",
                       z->parent->key, z->parent->parent->key);
                rightRotate(z->parent->parent);
            }
        }
        else
        {
            RBNode *uncle = gp->left;
            if (uncle->color == RED)
            {
                printf("    recolor: parent %d and uncle %d -> BLACK, grandparent %d -> RED\n",
                       z->parent->key, uncle->key, gp->key);
                z->parent->color = BLACK;
                uncle->color = BLACK;
                gp->color = RED;
                z = gp;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                printf("    recolor: parent %d -> BLACK, grandparent %d -> RED\n",
                       z->parent->key, z->parent->parent->key);
                leftRotate(z->parent->parent);
            }
        }
    }
    if (root->color == RED)
        root->color = BLACK;
}

int insertKey(int key)
{
    if (searchNode(key) != NIL)
    {
        printf("Key %d already exists. Duplicate not inserted.\n", key);
        return 0;
    }
    RBNode *z = (RBNode *)malloc(sizeof(RBNode));
    if (z == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    z->key = key;
    z->color = RED;
    z->left = z->right = NIL;

    RBNode *y = NIL, *x = root;
    while (x != NIL)
    {
        y = x;
        x = (key < x->key) ? x->left : x->right;
    }
    z->parent = y;
    if (y == NIL)
        root = z;
    else if (key < y->key)
        y->left = z;
    else
        y->right = z;
    nodeCount++;

    printf("Insert %d\n", key);
    insertFixup(z);
    return 1;
}

void transplant(RBNode *u, RBNode *v)
{
    if (u->parent == NIL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;
    v->parent = u->parent;
}

void deleteFixup(RBNode *x)
{
    while (x != root && x->color == BLACK)
    {
        if (x == x->parent->left)
        {
            RBNode *w = x->parent->right;
            if (w->color == RED)
            {
                printf("    case 1: sibling %d is RED -> recolor and rotate\n", w->key);
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK)
            {
                printf("    case 2: sibling %d has black children -> recolor sibling RED\n", w->key);
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right->color == BLACK)
                {
                    printf("    case 3: sibling's near child is RED -> recolor and rotate\n");
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                printf("    case 4: sibling's far child is RED -> recolor and rotate\n");
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        }
        else
        {
            RBNode *w = x->parent->left;
            if (w->color == RED)
            {
                printf("    case 1: sibling %d is RED -> recolor and rotate\n", w->key);
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK)
            {
                printf("    case 2: sibling %d has black children -> recolor sibling RED\n", w->key);
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left->color == BLACK)
                {
                    printf("    case 3: sibling's near child is RED -> recolor and rotate\n");
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                printf("    case 4: sibling's far child is RED -> recolor and rotate\n");
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

int deleteKey(int key)
{
    RBNode *z = searchNode(key);
    if (z == NIL)
    {
        printf("Key %d not found. Nothing deleted.\n", key);
        return 0;
    }
    printf("Delete %d\n", key);

    RBNode *y = z, *x;
    int yOriginalColor = y->color;

    if (z->left == NIL)
    {
        x = z->right;
        transplant(z, z->right);
    }
    else if (z->right == NIL)
    {
        x = z->left;
        transplant(z, z->left);
    }
    else
    {
        y = treeMin(z->right);
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z)
            x->parent = y;
        else
        {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    free(z);
    nodeCount--;

    if (yOriginalColor == BLACK)
        deleteFixup(x);
    NIL->parent = NIL;
    return 1;
}

void inorder(RBNode *x)
{
    if (x == NIL)
        return;
    inorder(x->left);
    printf("%d(%c) ", x->key, x->color == RED ? 'R' : 'B');
    inorder(x->right);
}

void preorder(RBNode *x)
{
    if (x == NIL)
        return;
    printf("%d(%c) ", x->key, x->color == RED ? 'R' : 'B');
    preorder(x->left);
    preorder(x->right);
}

void levelOrder(void)
{
    if (root == NIL)
        return;
    RBNode **q = (RBNode **)malloc(nodeCount * sizeof(RBNode *));
    int head = 0, tail = 0, level = 0;
    q[tail++] = root;
    while (head < tail)
    {
        int cnt = tail - head;
        printf("  Level %d: ", level++);
        for (int i = 0; i < cnt; i++)
        {
            RBNode *x = q[head++];
            printf("%d(%c) ", x->key, x->color == RED ? 'R' : 'B');
            if (x->left != NIL)
                q[tail++] = x->left;
            if (x->right != NIL)
                q[tail++] = x->right;
        }
        printf("\n");
    }
    free(q);
}

void displayTree(void)
{
    if (root == NIL)
    {
        printf("Red-Black Tree is empty.\n");
        return;
    }
    printf("Inorder   : ");
    inorder(root);
    printf("\nPreorder  : ");
    preorder(root);
    printf("\nLevel-order:\n");
    levelOrder();
    printf("(R = red, B = black)\n");
}

int checkNode(RBNode *x, long long lo, long long hi)
{
    if (x == NIL)
        return 1;
    if (x->key <= lo || x->key >= hi)
        return -1;
    if (x->color == RED && (x->left->color == RED || x->right->color == RED))
        return -1;
    if (x->left != NIL && x->left->parent != x)
        return -1;
    if (x->right != NIL && x->right->parent != x)
        return -1;
    int l = checkNode(x->left, lo, x->key);
    int r = checkNode(x->right, x->key, hi);
    if (l == -1 || r == -1 || l != r)
        return -1;
    return l + (x->color == BLACK ? 1 : 0);
}

int verifyProperties(int quiet)
{
    int ok = 1;
    if (NIL->color != BLACK)
        ok = 0;
    if (root != NIL && root->color != BLACK)
        ok = 0;
    if (root != NIL && root->parent != NIL)
        ok = 0;
    if (ok && checkNode(root, -(1LL << 40), (1LL << 40)) == -1)
        ok = 0;

    if (ok)
    {
        if (!quiet)
            printf("All Red-Black properties hold:\n"
                   "  1. every node is red or black\n"
                   "  2. root is black\n"
                   "  3. leaves (NIL) are black\n"
                   "  4. red nodes have only black children\n"
                   "  5. every path has the same number of black nodes\n"
                   "  (and BST ordering is intact)\n");
        else
            printf("  [Check] Red-Black properties verified: OK\n");
    }
    else
        printf("  [Check] Red-Black properties VIOLATED!\n");
    return ok;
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
        if (insertKey(v))
            verifyProperties(1);
    }
}

void doSearch(void)
{
    int k;
    printf("Enter key to search: ");
    if (!readInt(&k))
        return;
    RBNode *n = searchNode(k);
    if (n == NIL)
        printf("Key %d NOT FOUND.\n", k);
    else
        printf("Key %d FOUND (color %s).\n", k, colorName(n->color));
}

void doMinMax(void)
{
    if (root == NIL)
    {
        printf("Red-Black Tree is empty.\n");
        return;
    }
    RBNode *mn = treeMin(root), *mx = treeMax(root);
    printf("Minimum key = %d (%s)\n", mn->key, colorName(mn->color));
    printf("Maximum key = %d (%s)\n", mx->key, colorName(mx->color));
}

void doDelete(void)
{
    int k;
    printf("Enter key to delete: ");
    if (!readInt(&k))
        return;
    if (deleteKey(k))
    {
        printf("Key %d deleted.\n", k);
        verifyProperties(1);
    }
}

int main(void)
{
    int choice;
    initTree();

    do
    {
        printf("\n========== RED-BLACK TREE ==========\n");
        printf("1. Create empty Red-Black Tree\n");
        printf("2. Insert keys (recoloring and rotations are shown)\n");
        printf("3. Display (inorder, preorder, level-order with colors)\n");
        printf("4. Search a key\n");
        printf("5. Find minimum and maximum keys\n");
        printf("6. Delete a key (recoloring and rotations are shown)\n");
        printf("7. Verify Red-Black properties\n");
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
            clearTree();
            printf("Empty Red-Black Tree created.\n");
            break;
        case 2:
            insertMany();
            break;
        case 3:
            displayTree();
            break;
        case 4:
            doSearch();
            break;
        case 5:
            doMinMax();
            break;
        case 6:
            doDelete();
            break;
        case 7:
            verifyProperties(0);
            break;
        case 0:
            clearTree();
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
