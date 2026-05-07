#include "train.h"

// --- Queue Operations (Circular Doubly Linked) ---

Node *createNode(Train t)
{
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

// Simple Enqueue & Deque Enqueue Rear
void enqueueRear(Node **front, Node **rear, Train t)
{
    Node *newNode = createNode(t);
    if (*front == NULL)
    {
        *front = *rear = newNode;
        (*front)->next = *front; // Circular link
        (*front)->prev = *front; // Circular link
    }
    else
    {
        newNode->prev = *rear;
        newNode->next = *front;
        (*rear)->next = newNode;
        (*front)->prev = newNode;
        *rear = newNode;
    }
    printf("Train %d enqueued at rear.\n", t.trainNumber);
}

// Deque Enqueue Front
void enqueueFront(Node **front, Node **rear, Train t)
{
    Node *newNode = createNode(t);
    if (*front == NULL)
    {
        *front = *rear = newNode;
        (*front)->next = *front;
        (*front)->prev = *front;
    }
    else
    {
        newNode->next = *front;
        newNode->prev = *rear;
        (*front)->prev = newNode;
        (*rear)->next = newNode;
        *front = newNode;
    }
    printf("Train %d enqueued at front.\n", t.trainNumber);
}

// Priority Enqueue (Shortest Travel Time)
void priorityEnqueue(Node **front, Node **rear, Train t)
{
    if (*front == NULL || t.travelTime < (*front)->data.travelTime)
    {
        enqueueFront(front, rear, t);
        return;
    }

    Node *newNode = createNode(t);
    Node *current = *front;

    // Traverse to find the right spot, stop before we loop back to front
    while (current->next != *front && current->next->data.travelTime <= t.travelTime)
    {
        current = current->next;
    }

    if (current == *rear)
    {
        // If it belongs at the very end
        free(newNode); // Avoid memory leak
        enqueueRear(front, rear, t);
    }
    else
    {
        // Insert in the middle
        newNode->next = current->next;
        newNode->prev = current;
        current->next->prev = newNode;
        current->next = newNode;
        printf("Train %d priority enqueued.\n", t.trainNumber);
    }
}

// Simple Dequeue & Deque Dequeue Front
void dequeueFront(Node **front, Node **rear)
{
    if (*front == NULL)
    {
        printf("Queue Underflow! Nothing to dequeue.\n");
        return;
    }
    Node *temp = *front;
    printf("Train %d dequeued from front.\n", temp->data.trainNumber);

    if (*front == *rear)
    { // Only one element
        *front = *rear = NULL;
    }
    else
    {
        *front = (*front)->next;
        (*front)->prev = *rear;
        (*rear)->next = *front;
    }
    free(temp);
}

// Deque Dequeue Rear
void dequeueRear(Node **front, Node **rear)
{
    if (*rear == NULL)
    {
        printf("Queue Underflow! Nothing to dequeue.\n");
        return;
    }
    Node *temp = *rear;
    printf("Train %d dequeued from rear.\n", temp->data.trainNumber);

    if (*front == *rear)
    { // Only one element
        *front = *rear = NULL;
    }
    else
    {
        *rear = (*rear)->prev;
        (*rear)->next = *front;
        (*front)->prev = *rear;
    }
    free(temp);
}

// Display Queue
void displayQueue(Node *front)
{
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("\n--- Queue Contents (Front to Rear) ---\n");
    Node *current = front;
    do
    {
        printf("Train #%d to %s (%.2lf hours)\n",
               current->data.trainNumber, current->data.destination, current->data.travelTime);
        current = current->next;
    } while (current != front); // Stop when we circle back
}

// --- Search Operations ---

void searchByValue(Node *front, int number)
{
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }
    Node *current = front;
    int pos = 1;
    do
    {
        if (current->data.trainNumber == number)
        {
            printf("Found Train %d to %s at position %d.\n", number, current->data.destination, pos);
            return;
        }
        current = current->next;
        pos++;
    } while (current != front);
    printf("Train %d not found.\n", number);
}

void searchByPosition(Node *front, int position)
{
    if (front == NULL || position < 1)
    {
        printf("Invalid search.\n");
        return;
    }
    Node *current = front;
    int pos = 1;
    do
    {
        if (pos == position)
        {
            printf("Position %d contains Train %d to %s.\n", pos, current->data.trainNumber, current->data.destination);
            return;
        }
        current = current->next;
        pos++;
    } while (current != front);
    printf("Position %d is out of bounds.\n", position);
}

// --- File Operations ---

void saveQueueToFile(Node *front, const char *filename)
{
    if (front == NULL)
    {
        printf("Queue is empty, nothing to save.\n");
        return;
    }
    FILE *file;
    if (strstr(filename, ".txt"))
    {
        file = fopen(filename, "w");
        if (!file)
        {
            printf("Error opening file for writing.\n");
            return;
        }

        Node *current = front;
        do
        {
            fprintf(file, "%d|%s|%d:%d|%d:%d|%d|%.2lf\n",
                    current->data.trainNumber, current->data.destination,
                    current->data.departure.hour, current->data.departure.minute,
                    current->data.arrival.hour, current->data.arrival.minute,
                    (int)current->data.days, current->data.travelTime);
            current = current->next;
        } while (current != front);
    }
    else
    {
        file = fopen(filename, "wb");
        if (!file)
        {
            printf("Error opening file for writing.\n");
            return;
        }

        Node *current = front;
        do
        {
            fwrite(&(current->data), sizeof(Train), 1, file);
            current = current->next;
        } while (current != front);
    }

    fclose(file);
    printf("Queue successfully saved to %s.\n", filename);
}

void loadQueueFromFile(Node **front, Node **rear, const char *filename)
{
    FILE *file;
    Train t;
    int daysInt; // Temporary variable to read the enum value

    if (strstr(filename, ".txt"))
    {
        file = fopen(filename, "r");
        if (!file)
        {
            printf("Error opening file for reading.\n");
            return;
        }

        // Read until the end of the file
        while (fscanf(file, "%d|%99[^|]|%d:%d|%d:%d|%d|%lf\n",
                      &t.trainNumber, t.destination,
                      &t.departure.hour, &t.departure.minute,
                      &t.arrival.hour, &t.arrival.minute,
                      &daysInt, &t.travelTime) == 8)
        {
            t.days = (CirculationDays)daysInt; // Cast back to enum
            enqueueRear(front, rear, t);
        }
    }
    else
    {
        file = fopen(filename, "rb");
        if (!file)
        {
            printf("Error opening file for reading.\n");
            return;
        }

        while (fread(&t, sizeof(Train), 1, file) == 1)
        {
            enqueueRear(front, rear, t);
        }
    }
    fclose(file);
    printf("Queue successfully loaded from %s.\n", filename);
}

void deleteFile()
{
    char filename[256];
    printf("Enter filename to delete (e.g., data.txt): ");
    scanf("%255s", filename);
    if (remove(filename) == 0)
    {
        printf("File '%s' deleted successfully.\n", filename);
    }
    else
    {
        printf("Error: Unable to delete the file (it may not exist).\n");
    }
}

// --- Main Menu ---

int main()
{
    Node *queueFront = NULL;
    Node *queueRear = NULL;
    int choice;
    char filename[256];

    while (1)
    {
        printf("\n=== COMPLETE QUEUE MENU ===\n");
        printf("1. Enqueue Rear (Simple / Deque)\n");
        printf("2. Enqueue Front (Deque)\n");
        printf("3. Priority Enqueue (Fastest Travel)\n");
        printf("4. Dequeue Front (Simple / Deque)\n");
        printf("5. Dequeue Rear (Deque)\n");
        printf("6. Display Queue\n");
        printf("7. Search by Value (Train #)\n");
        printf("8. Search by Position\n");
        printf("9. Save to File\n");
        printf("10. Load from File\n");
        printf("11. Delete a File\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        // Clear input buffer just in case, though your train.h does this too
        while (getchar() != '\n')
            ;

        switch (choice)
        {
        case 1:
            enqueueRear(&queueFront, &queueRear, inputTrainData());
            break;
        case 2:
            enqueueFront(&queueFront, &queueRear, inputTrainData());
            break;
        case 3:
            priorityEnqueue(&queueFront, &queueRear, inputTrainData());
            break;
        case 4:
            dequeueFront(&queueFront, &queueRear);
            break;
        case 5:
            dequeueRear(&queueFront, &queueRear);
            break;
        case 6:
            displayQueue(queueFront);
            break;
        case 7:
        {
            int num;
            printf("Enter Train Number: ");
            scanf("%d", &num);
            searchByValue(queueFront, num);
            break;
        }
        case 8:
        {
            int pos;
            printf("Enter Position: ");
            scanf("%d", &pos);
            searchByPosition(queueFront, pos);
            break;
        }
        case 9:
            printf("Enter filename to save (e.g., q.txt or q.bin): ");
            scanf("%255s", filename);
            saveQueueToFile(queueFront, filename);
            break;
        case 10:
            printf("Enter filename to load (e.g., q.txt or q.bin): ");
            scanf("%255s", filename);
            loadQueueFromFile(&queueFront, &queueRear, filename);
            break;
        case 11:
            deleteFile();
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}