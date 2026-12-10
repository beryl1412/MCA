#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *left, *right;
} Node;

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

Node *createNode(int value)
{
    Node *n = (Node *)malloc(sizeof(Node));
    if (n == NULL)
    {
        printf("Error: memory allocation failed.\n");
        exit(1);
    }
    n->data = value;
    n->left = n->right = NULL;
    return n;
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
        return createNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    else
        printf("Element %d already exists. Duplicate not inserted.\n", value);
    return root;
}

Node *findMin(Node *root)
{
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node *removeMin(Node *root)
{
    if (root->left == NULL)
    {
        Node *right = root->right;
        free(root);
        return right;
    }
    root->left = removeMin(root->left);
    return root;
}

Node *deleteNode(Node *root, int key, int *found)
{
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key, found);
    else if (key > root->data)
        root->right = deleteNode(root->right, key, found);
    else
    {
        *found = 1;

        if (root->left == NULL && root->right == NULL)
        {
            printf("Deleting %d: Case (a) - leaf node.\n", key);
            free(root);
            return NULL;
        }

        if (root->left == NULL || root->right == NULL)
        {
            Node *child = (root->left != NULL) ? root->left : root->right;
            printf("Deleting %d: Case (b) - node with one child (%d replaces it).\n", key, child->data);
            free(root);
            return child;
        }

        Node *succ = findMin(root->right);
        printf("Deleting %d: Case (c) - two children (replaced by inorder successor %d).\n", key, succ->data);
        root->data = succ->data;
        root->right = removeMin(root->right);
    }
    return root;
}

void search(Node *root, int key)
{
    Node *cur = root;
    while (cur != NULL)
    {
        if (key == cur->data)
        {
            printf("Search successful: %d is FOUND in the BST.\n", key);
            return;
        }
        cur = (key < cur->data) ? cur->left : cur->right;
    }
    printf("Search unsuccessful: %d is NOT FOUND in the BST.\n", key);
}

void inorder(Node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(Node *root)
{
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root)
{
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void display(const char *name, void (*traversal)(Node *), Node *root)
{
    if (root == NULL)
    {
        printf("%s: tree is empty.\n", name);
        return;
    }
    printf("%s: ", name);
    traversal(root);
    printf("\n");
}

void freeTree(Node *root)
{
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void)
{
    Node *root = NULL;
    int choice, value, found;

    do
    {
        printf("\n========= BINARY SEARCH TREE =========\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Search\n");
        printf("4. Inorder traversal\n");
        printf("5. Preorder traversal\n");
        printf("6. Postorder traversal\n");
        printf("0. Exit\n");
        printf("======================================\n");
        printf("Enter your choice: ");
        if (!readInt(&choice))
        {
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            printf("Enter element to insert: ");
            if (readInt(&value))
            {
                root = insert(root, value);
            }
            break;
        case 2:
            printf("Enter element to delete: ");
            if (readInt(&value))
            {
                found = 0;
                root = deleteNode(root, value, &found);
                if (!found)
                    printf("Element %d not found. Nothing deleted.\n", value);
            }
            break;
        case 3:
            printf("Enter element to search: ");
            if (readInt(&value))
                search(root, value);
            break;
        case 4:
            display("Inorder", inorder, root);
            break;
        case 5:
            display("Preorder", preorder, root);
            break;
        case 6:
            display("Postorder", postorder, root);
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
