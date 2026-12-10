#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Node structure for linked list
typedef struct Node 
{
    int data;
    struct Node *next;
} Node;

// Set ADT structure using linked list
typedef struct 
{
    Node *head;
    int size;
} Set;

// Initialize an empty set
void initSet(Set *s) 
{
    s->head = NULL;
    s->size = 0;
}

// Free all memory allocated for the set
void freeSet(Set *s) 
{
    Node *current = s->head;
    while (current != NULL) 
    {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    s->head = NULL;
    s->size = 0;
}

// Check if element exists in set
int contains(Set *s, int element) 
{
    Node *current = s->head;
    while (current != NULL) 
    {
        if (current->data == element)
            return 1;
        current = current->next;
    }
    return 0;
}

// Insert an element into the set (at the beginning for O(1) insertion)
int insert(Set *s, int element) 
{
    if (contains(s, element)) 
    {
        printf("Error: Element %d already exists (duplicates not allowed)\n", element);
        return 0;
    }
    
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) 
    {
        printf("Error: Memory allocation failed\n");
        return 0;
    }
    
    newNode->data = element;
    newNode->next = s->head;
    s->head = newNode;
    s->size++;
    return 1;
}

// Delete an element from the set
int deleteElement(Set *s, int element) 
{
    if (s->head == NULL) 
    {
        printf("Error: Set is empty. Cannot delete %d\n", element);
        return 0;
    }
    
    Node *current = s->head;
    Node *prev = NULL;
    
    // Search for the element
    while (current != NULL && current->data != element) 
    {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL) 
    {
        printf("Error: Element %d not found in set\n", element);
        return 0;
    }
    
    // Delete the node
    if (prev == NULL) 
    {
        // Deleting the head node
        s->head = current->next;
    } else 
    {
        prev->next = current->next;
    }
    
    free(current);
    s->size--;
    printf("Element %d deleted successfully\n", element);
    return 1;
}

// Search for an element in the set
int search(Set *s, int element) 
{
    return contains(s, element);
}

// Display all elements of the set
void display(Set *s) 
{
    if (s->head == NULL) 
    {
        printf("{ } (empty set)\n");
        return;
    }
    
    printf("{ ");
    Node *current = s->head;
    while (current != NULL) 
    {
        printf("%d", current->data);
        if (current->next != NULL)
            printf(", ");
        current = current->next;
    }
    printf(" }\n");
}

// Create a copy of a set
Set copySet(Set *s) 
{
    Set newSet;
    initSet(&newSet);
    
    Node *current = s->head;
    while (current != NULL) {
        insert(&newSet, current->data);
        current = current->next;
    }
    
    return newSet;
}

// Find union of two sets
Set unionSet(Set *a, Set *b) 
{
    Set result = copySet(a);  // Start with all elements of A
    
    // Add elements of B (insert checks for duplicates)
    Node *current = b->head;
    while (current != NULL) 
    {
        // Silent insert (no error message for duplicates in union)
        if (!contains(&result, current->data)) 
        {
            Node *newNode = (Node *)malloc(sizeof(Node));
            if (newNode != NULL) {
                newNode->data = current->data;
                newNode->next = result.head;
                result.head = newNode;
                result.size++;
            }
        }
        current = current->next;
    }
    
    return result;
}

// Find intersection of two sets
Set intersectionSet(Set *a, Set *b) 
{
    Set result;
    initSet(&result);
    
    Node *current = a->head;
    while (current != NULL) 
    {
        if (contains(b, current->data)) 
        {
            // Silent insert
            Node *newNode = (Node *)malloc(sizeof(Node));
            if (newNode != NULL) 
            {
                newNode->data = current->data;
                newNode->next = result.head;
                result.head = newNode;
                result.size++;
            }
        }
        current = current->next;
    }
    
    return result;
}

// Find difference of two sets (A - B)
Set differenceSet(Set *a, Set *b) 
{
    Set result;
    initSet(&result);
    
    Node *current = a->head;
    while (current != NULL) 
    {
        if (!contains(b, current->data)) 
        {
            // Silent insert
            Node *newNode = (Node *)malloc(sizeof(Node));
            if (newNode != NULL) 
            {
                newNode->data = current->data;
                newNode->next = result.head;
                result.head = newNode;
                result.size++;
            }
        }
        current = current->next;
    }
    
    return result;
}

// Check if two sets are equal
int isEqual(Set *a, Set *b) 
{
    if (a->size != b->size)
        return 0;
    
    Node *current = a->head;
    while (current != NULL) 
    {
        if (!contains(b, current->data))
            return 0;
        current = current->next;
    }
    return 1;
}

// Check if set A is a subset of set B
int isSubset(Set *a, Set *b) 
{
    if (a->size > b->size)
        return 0;
    
    Node *current = a->head;
    while (current != NULL) 
    {
        if (!contains(b, current->data))
            return 0;
        current = current->next;
    }
    return 1;
}

// Find cardinality (number of elements) of a set
int cardinality(Set *s) 
{
    return s->size;
}

// Find minimum element in the set
int findMin(Set *s) 
{
    if (s->head == NULL) 
    {
        printf("Error: Set is empty\n");
        return INT_MAX;  // Return sentinel value for empty set
    }
    
    int min = s->head->data;
    Node *current = s->head->next;
    
    while (current != NULL) 
    {
        if (current->data < min)
            min = current->data;
        current = current->next;
    }
    
    return min;
}

// Find maximum element in the set
int findMax(Set *s) 
{
    if (s->head == NULL) 
    {
        printf("Error: Set is empty\n");
        return INT_MIN;  // Return sentinel value for empty set
    }
    
    int max = s->head->data;
    Node *current = s->head->next;
    
    while (current != NULL) 
    {
        if (current->data > max)
            max = current->data;
        current = current->next;
    }
    
    return max;
}

// Create a set by inserting elements
void createSet(Set *s) 
{
    int n, value;
    freeSet(s);
    initSet(s);
    
    printf("How many elements do you want to insert? ");
    if (scanf("%d", &n) != 1 || n < 0) { printf("Invalid element count.\n"); return; }
    
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) 
    {
        printf("Element %d: ", i + 1);
        scanf("%d", &value);
        if (!insert(s, value)) 
        {
            printf("Please enter a different value.\n");
            i--; // Retry this element
        }
    }
    printf("Set created successfully!\n");
}


// Main function with menu-driven interface
int main() 
{
    Set setA, setB, result;
    int choice, element;
    
    initSet(&setA);
    initSet(&setB);
    
    do {
        printf("\n=============================================\n");
        printf("1.  Create Set A\n");
        printf("2.  Create Set B\n");
        printf("3.  Insert element into Set A\n");
        printf("4.  Insert element into Set B\n");
        printf("5.  Delete element from Set A\n");
        printf("6.  Delete element from Set B\n");
        printf("7.  Search element in Set A\n");
        printf("8.  Search element in Set B\n");
        printf("9.  Display Set A\n");
        printf("10. Display Set B\n");
        printf("11. Union of Set A and Set B\n");
        printf("12. Intersection of Set A and Set B\n");
        printf("13. Difference (A - B)\n");
        printf("14. Difference (B - A)\n");
        printf("15. Check if Set A equals Set B\n");
        printf("16. Check if Set A is subset of Set B\n");
        printf("17. Check if Set B is subset of Set A\n");
        printf("18. Cardinality of Set A\n");
        printf("19. Cardinality of Set B\n");
        printf("20. Find minimum in Set A\n");
        printf("21. Find maximum in Set A\n");
        printf("22. Find minimum in Set B\n");
        printf("23. Find maximum in Set B\n");
        printf("0.  Exit\n");
        printf("================================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("\n--- Create Set A ---\n");
                createSet(&setA);
                break;
                
            case 2:
                printf("\n--- Create Set B ---\n");
                createSet(&setB);
                break;
                
            case 3:
                printf("Enter element to insert into Set A: ");
                scanf("%d", &element);
                if (insert(&setA, element))
                    printf("Element %d inserted successfully\n", element);
                break;
                
            case 4:
                printf("Enter element to insert into Set B: ");
                scanf("%d", &element);
                if (insert(&setB, element))
                    printf("Element %d inserted successfully\n", element);
                break;
                
            case 5:
                printf("Enter element to delete from Set A: ");
                scanf("%d", &element);
                deleteElement(&setA, element);
                break;
                
            case 6:
                printf("Enter element to delete from Set B: ");
                scanf("%d", &element);
                deleteElement(&setB, element);
                break;
                
            case 7:
                printf("Enter element to search in Set A: ");
                scanf("%d", &element);
                if (search(&setA, element))
                    printf("Element %d FOUND in Set A\n", element);
                else
                    printf("Element %d NOT FOUND in Set A\n", element);
                break;
                
            case 8:
                printf("Enter element to search in Set B: ");
                scanf("%d", &element);
                if (search(&setB, element))
                    printf("Element %d FOUND in Set B\n", element);
                else
                    printf("Element %d NOT FOUND in Set B\n", element);
                break;
                
            case 9:
                printf("Set A = ");
                display(&setA);
                break;
                
            case 10:
                printf("Set B = ");
                display(&setB);
                break;
                
            case 11:
                result = unionSet(&setA, &setB);
                printf("A ∪ B = ");
                display(&result);
                freeSet(&result);
                break;
                
            case 12:
                result = intersectionSet(&setA, &setB);
                printf("A ∩ B = ");
                display(&result);
                freeSet(&result);
                break;
                
            case 13:
                result = differenceSet(&setA, &setB);
                printf("A - B = ");
                display(&result);
                freeSet(&result);
                break;
                
            case 14:
                result = differenceSet(&setB, &setA);
                printf("B - A = ");
                display(&result);
                freeSet(&result);
                break;
                
            case 15:
                if (isEqual(&setA, &setB))
                    printf("Set A and Set B are EQUAL\n");
                else
                    printf("Set A and Set B are NOT EQUAL\n");
                break;
                
            case 16:
                if (isSubset(&setA, &setB))
                    printf("Set A IS a subset of Set B\n");
                else
                    printf("Set A is NOT a subset of Set B\n");
                break;
                
            case 17:
                if (isSubset(&setB, &setA))
                    printf("Set B IS a subset of Set A\n");
                else
                    printf("Set B is NOT a subset of Set A\n");
                break;
                
            case 18:
                printf("Cardinality of Set A = %d\n", cardinality(&setA));
                break;
                
            case 19:
                printf("Cardinality of Set B = %d\n", cardinality(&setB));
                break;
                
            case 20:
                if (setA.head != NULL)
                    printf("Minimum element in Set A = %d\n", findMin(&setA));
                else
                    printf("Set A is empty\n");
                break;
                
            case 21:
                if (setA.head != NULL)
                    printf("Maximum element in Set A = %d\n", findMax(&setA));
                else
                    printf("Set A is empty\n");
                break;
                
            case 22:
                if (setB.head != NULL)
                    printf("Minimum element in Set B = %d\n", findMin(&setB));
                else
                    printf("Set B is empty\n");
                break;
                
            case 23:
                if (setB.head != NULL)
                    printf("Maximum element in Set B = %d\n", findMax(&setB));
                else
                    printf("Set B is empty\n");
                break;
                
            case 0:
                printf("Freeing memory and exiting program...\n");
                freeSet(&setA);
                freeSet(&setB);
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } 
    while (choice != 0);
    return 0;
}

