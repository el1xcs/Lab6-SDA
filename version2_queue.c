#include "train.h"

Node *createNode(Train t)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode)
        exit(1);
    newNode->data = t;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

// add elements to the tail of the queue
void enqueue(Node **front, Node **rear, Train t)
{
    Node *newNode = createNode(t);

    if (*rear == NULL)
    {
        *front = *rear = newNode;
    }
    else
    {
        (*rear)->next = newNode;
        newNode->prev = *rear;
        *rear = newNode;
    }
    printf("Train %d enqueued.\n", t.trainNumber);
}

// priority queue, then sort by time
void priorityEnqueue(Node **front, Node **rear, Train t)
{
    Node *newNode = createNode(t);

    if (*front == NULL)
    {
        *front = *rear = newNode;
        return;
    }

    // shortest time goes to the front
    if (t.travelTime < (*front)->data.travelTime)
    {
        newNode->next = *front;
        (*front)->prev = newNode;
        *front = newNode;
    }
    // find correct spot
    else
    {
        Node *current = *front;

        // until longer time
        while (current->next != NULL && current->next->data.travelTime <= t.travelTime)
        {
            current = current->next;
        }

        newNode->next = current->next;

        // update pointer
        if (current->next != NULL)
        {
            current->next->prev = newNode;
        }
        else
        {
            // if at the end, update rear
            *rear = newNode;
        }

        newNode->prev = current;
        current->next = newNode;
    }
    printf("Train %d priority enqueued.\n", t.trainNumber);
}

// remove from the front
void dequeue(Node **front, Node **rear)
{
    if (*front == NULL)
    {
        printf("Queue Underflow! Nothing to dequeue.\n");
        return;
    }

    Node *temp = *front;

    // Move front pointer to the next element
    *front = (*front)->next;

    // if the queue is empty, make rear null
    if (*front == NULL)
    {
        *rear = NULL;
    }
    else
    {
        (*front)->prev = NULL;
    }

    printf("Train %d dequeued.\n", temp->data.trainNumber);
    free(temp);
}

// from front to rear
void displayQueue(Node *front)
{
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("\n--- Queue Contents (Front to Rear) ---\n");
    Node *current = front;
    while (current != NULL)
    {
        printf("Train #%d to %s (%.2f hours)\n", current->data.trainNumber, current->data.destination, current->data.travelTime);
        current = current->next;
    }
}

// Linear search through the linked lis
void searchQueueByNumber(Node *front, int number)
{
    Node *current = front;
    int pos = 1;
    while (current != NULL)
    {
        if (current->data.trainNumber == number)
        {
            printf("Found Train %d to %s at position %d (from front).\n", number, current->data.destination, pos);
            return;
        }
        current = current->next;
        pos++;
    }
    printf("Train %d not found in Queue.\n", number);
}

void saveQueueToFile(Node *front, const char *filename)
{
    FILE *file;

    if (strstr(filename, ".txt"))
    {
        file = fopen(filename, "w");
        Node *current = front;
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
        file = fopen(filename, "wb");
        Node *current = front;
        while (current != NULL)
        {
            fwrite(&(current->data), sizeof(Train), 1, file);
            current = current->next;
        }
    }

    if (file)
    {
        fclose(file);
        printf("Queue successfully saved to %s.\n", filename);
    }
}

int main()
{
    Node *queueFront = NULL;
    Node *queueRear = NULL;
    int choice;
    char filename[256];

    while (1)
    {
        printf("\n=== QUEUE MENU ===\n");
        printf("1. Simple Enqueue\n2. Priority Enqueue (Fastest Travel Time)\n3. Dequeue\n4. Display Queue\n5. Search Queue\n6. Save to File\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            enqueue(&queueFront, &queueRear, inputTrainData());
            break;
        case 2:
            priorityEnqueue(&queueFront, &queueRear, inputTrainData());
            break;
        case 3:
            dequeue(&queueFront, &queueRear);
            break;
        case 4:
            displayQueue(queueFront);
            break;
        case 5:
        {
            int num;
            printf("Enter Train Number: ");
            scanf("%d", &num);
            searchQueueByNumber(queueFront, num);
            break;
        }
        case 6:
            printf("Enter filename (e.g., queue.txt or queue.bin): ");
            scanf("%s", filename);
            saveQueueToFile(queueFront, filename);
            break;
        case 0:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}