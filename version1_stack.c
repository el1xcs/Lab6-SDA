#include "train.h"

Node *createNode(Train t)
{
    // allocate memory for new heap
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = t;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// add elements to the top of the stack
void push(Node **top, Train t)
{
    Node *newNode = createNode(t);

    if (*top != NULL)
    {
        newNode->next = *top;
        (*top)->prev = newNode;
    }
    // update the top pointer
    *top = newNode;
    printf("Train %d pushed to Stack.\n", t.trainNumber);
}

// remove the elements from the top
void pop(Node **top)
{
    if (*top == NULL)
    {
        printf("Stack Underflow! Nothing to pop.\n");
        return;
    }

    Node *temp = *top;
    *top = (*top)->next;
    if (*top != NULL)
        (*top)->prev = NULL;
    printf("Train %d popped from Stack.\n", temp->data.trainNumber);
    free(temp);
}

// from top to bottom
void displayStack(Node *top)
{
    if (top == NULL)
    {
        printf("Stack is empty.\n");
        return;
    }
    printf("\n--- Stack Contents (Top to Bottom) ---\n");
    Node *current = top;

    while (current != NULL)
    {
        printf("Train #%d to %s (%.2f hours)\n", current->data.trainNumber, current->data.destination, current->data.travelTime);
        current = current->next;
    }
}

// Linear search through the linked list
void searchStackByNumber(Node *top, int number)
{
    Node *current = top;
    int pos = 1;
    while (current != NULL)
    {
        if (current->data.trainNumber == number)
        {
            printf("Found Train %d to %s at position %d (from top).\n", number, current->data.destination, pos);
            return;
        }
        current = current->next;
        pos++;
    }
    printf("Train %d not found in Stack.\n", number);
}

void saveStackToFile(Node *top, const char *filename)
{
    FILE *file;

    if (strstr(filename, ".txt"))
    {
        file = fopen(filename, "w");
        Node *current = top;
        while (current != NULL)
        {
            fprintf(file, "%d|%s|%d:%d|%d:%d|%d|%.2f\n",
                    current->data.trainNumber, current->data.destination,
                    current->data.departure.hour, current->data.departure.minute,
                    current->data.arrival.hour, current->data.arrival.minute,
                    current->data.days, current->data.travelTime);
            current = current->next;
        }
    }
    else
    {
        // in binary
        file = fopen(filename, "wb");
        Node *current = top;
        while (current != NULL)
        {
            fwrite(&(current->data), sizeof(Train), 1, file);
            current = current->next;
        }
    }

    if (file)
    {
        fclose(file);
        printf("Stack successfully saved to %s.\n", filename);
    }
}

int main()
{
    Node *stackTop = NULL; // Initialize empty stack
    int choice;
    char filename[256];

    // menu
    while (1)
    {
        printf("\n STACK MENU\n");
        printf("1. Push Train\n2. Pop Train\n3. Display Stack\n4. Search Stack\n5. Save to File\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            push(&stackTop, inputTrainData());
            break;
        case 2:
            pop(&stackTop);
            break;
        case 3:
            displayStack(stackTop);
            break;
        case 4:
        {
            int num;
            printf("Enter Train Number: ");
            scanf("%d", &num);
            searchStackByNumber(stackTop, num);
            break;
        }
        case 5:
            printf("Enter filename (e.g., stack.txt or stack.bin): ");
            scanf("%s", filename);
            saveStackToFile(stackTop, filename);
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}