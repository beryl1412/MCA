#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct 
{
    int elements[MAX_SIZE];
    int size;
} Set;



void initSet(Set *s) 
{   s->size = 0;  }

int isFull(Set *s) 
{   return s->size >= MAX_SIZE; }

int isEmpty(Set *s) 
{   return s->size == 0;  }

int contains(Set *s, int element) 
{
    for (int i = 0; i < s->size; i++) 
    {
        if (s->elements[i] == element)
            return 1;
    }
    return 0;
}

// Insert an element into the set
int insert(Set *s, int element) 
{
    if (isFull(s)) 
    {
        printf("Error: Set is full. Cannot insert %d\n", element);
        return 0;
    }
    if (contains(s, element)) 
    {
        printf("Error: Element %d already exists (duplicates not allowed)\n", element);
        return 0;
    }
    s->elements[s->size++] = element;
    return 1;
}


// Delete an element from the set
int deleteElement(Set *s, int element) 
{
    if (isEmpty(s)) 
    {
        printf("Error: Set is empty. Cannot delete %d\n", element);
        return 0;
    }
    
    int index = -1;
    for (int i = 0; i < s->size; i++) 
    {
        if (s->elements[i] == element) 
        {
            index = i;
            break;
        }
    }
    
    if (index == -1) 
    {
        printf("Error: Element %d not found in set\n", element);
        return 0;
    }
    
    // Shift elements to fill the gap
    for (int i = index; i < s->size - 1; i++) 
    {   s->elements[i] = s->elements[i + 1];  }
    s->size--;
    printf("Element %d deleted successfully\n", element);
    return 1;
}

// Search for an element in the set
int search(Set *s, int element) 
{   return contains(s, element);  }

// Display all elements of the set
void display(Set *s) 
{
    if (isEmpty(s)) 
    {
        printf("{ } (empty set)\n");
        return;
    }
    
    printf("{ ");
    for (int i = 0; i < s->size; i++) 
    {
        printf("%d", s->elements[i]);
        if (i < s->size - 1)
            printf(", ");
    }
    printf(" }\n");
}

// Check if two sets are equal
int isEqual(Set *a, Set *b) 
{
    if (a->size != b->size)
        return 0;
    
    for (int i = 0; i < a->size; i++) 
    {
        if (!contains(b, a->elements[i]))
            return 0;
    }
    return 1;
}

// Check if set A is a subset of set B
int isSubset(Set *a, Set *b) 
{
    if (a->size > b->size)
        return 0;
    
    for (int i = 0; i < a->size; i++) 
    {
        if (!contains(b, a->elements[i]))
            return 0;
    }
    return 1;
}

// Find cardinality (number of elements) of a set
int cardinality(Set *s) 
{   return s->size;   }



// Find union of two sets
Set unionSet(Set *a, Set *b) 
{
    Set result;
    initSet(&result);
    
    // Add all elements from first setdisplay
    for (int i = 0; i < a->size; i++) 
    {   insert(&result, a->elements[i]);  }
    
    // Add elements from second set (insert checks for duplicates)
    for (int i = 0; i < b->size; i++) 
    {   insert(&result, b->elements[i]);  }
    
    return result;
}

// Find intersection of two sets
Set intersectionSet(Set *a, Set *b) 
{
    Set result;
    initSet(&result);
    
    for (int i = 0; i < a->size; i++) 
    {
        if (contains(b, a->elements[i])) 
        {   insert(&result, a->elements[i]);  }
    }
    
    return result;
}

// Find difference of two sets (A - B)
Set differenceSet(Set *a, Set *b) 
{
    Set result;
    initSet(&result);
    
    for (int i = 0; i < a->size; i++) 
    {
        if (!contains(b, a->elements[i])) 
        {   insert(&result, a->elements[i]);  }
    }
    
    return result;
}

// Create a set by inserting elements
void createSet(Set *s) 
{
    int n, value;
    initSet(s);
    
    printf("How many elements do you want to insert? ");
    scanf("%d", &n);
    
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


int main()
{
    Set A, B, result;
    int ch, elem;
    initSet(&A);
    initSet(&B);
    
    do
    {
        printf("***************************************\n");
        printf("1)  Create Set A\n");
        printf("2)  Create Set B\n");
        printf("3)  Insert in Set A\n");
        printf("4)  Insert in Set B\n");
        printf("5)  Delete from Set A\n");
        printf("6)  Delete from Set B\n");
        printf("7)  Search in Set A\n");
        printf("8)  Search in Set B\n");
        printf("9)  Display Set A\n");
        printf("10) Display Set B\n");
        printf("11) Cardinality (length) of Set A\n");
        printf("12) Cardinality (length) of Set B\n");
        printf("13) Union of Sets (A ∪ B)\n");
        printf("14) Intersection of Sets (A ∩ B)\n");
        printf("15) Difference of Sets (A - B)\n");
        printf("16) Equality of Sets (A = B)\n");
        printf("17) Sets A is Subset of Set B\n");
        printf("18) Sets B is Subset of Set A\n");
        printf("0)  Exit\n");
        printf("***************************************\n");
        printf("Enter choice: ");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                createSet(&A);
                break;
            
            case 2:
                createSet(&B);
                break;
            
            case 3:
                printf("Enter element to insert into Set A: ");
                scanf("%d", &elem);
                if (insert(&A, elem))
                    printf("Element %d inserted successfully\n", elem);
                break;
            
            case 4:
                printf("Enter element to insert into Set B: ");
                scanf("%d", &elem);
                if (insert(&B, elem))
                    printf("Element %d inserted successfully\n", elem);
                break;
            
            case 5:
                printf("Enter element to delete into Set A: ");
                scanf("%d", &elem);
                deleteElement(&A, elem);
                break;
            
            case 6:
                printf("Enter element to delete into Set B: ");
                scanf("%d", &elem);
                deleteElement(&B, elem);
                break;
            
            case 7:
                printf("Enter element to search in Set A: ");
                scanf("%d", &elem);
                if (search(&A, elem))
                    printf("Element %d FOUND in Set A\n", elem);
                else
                    printf("Element %d NOT FOUND in Set A\n", elem);
                break;
            
            case 8:
                printf("Enter element to search in Set B: ");
                scanf("%d", &elem);
                if (search(&B, elem))
                    printf("Element %d FOUND in Set B\n", elem);
                else
                    printf("Element %d NOT FOUND in Set B\n", elem);
                break;
                
            case 9:
                printf("Set A = ");
                display(&A);
                break;
                
            case 10:
                printf("Set B = ");
                display(&B);
                break;
                
            case 11:
                printf("Cardinality of Set A = %d\n", cardinality(&A));
                break;
            
            case 12:
                printf("Cardinality of Set B = %d\n", cardinality(&B));
                break;
            
            case 13:
                result = unionSet(&A, &B);
                printf("A ∪ B = ");
                display(&result);
                break;
            
            case 14:
                result = intersectionSet(&A, &B);
                printf("A ∩ B = ");
                display(&result);
                break;
            
            case 15:
                result = differenceSet(&A, &B);
                printf("A - B = ");
                display(&result);
                break;
            
            case 16:
                if (isEqual(&A, &B))
                    printf("Set A and Set B are EQUAL\n");
                else
                    printf("Set A and Set B are NOT EQUAL\n");
                break;
            
            case 17:
                if (isSubset(&A, &B))
                    printf("Set A IS a subset of Set B\n");
                else
                    printf("Set A is NOT a subset of Set B\n");
                break;
            
            case 18:
                if (isSubset(&B, &A))
                    printf("Set B IS a subset of Set A\n");
                else
                    printf("Set B is NOT a subset of Set A\n");
                break;
                
            case 0:
                printf("End...");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
            
        }
        
        
    }
    while(ch!=0);
    return 0;
}

