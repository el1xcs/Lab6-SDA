#ifndef TRAIN_H
#define TRAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom Data Type definitions
typedef enum
{
    DAILY = 1,
    ODD,
    EVEN
} CirculationDays;

typedef struct
{
    int hour;
    int minute;
} Time;

typedef struct
{
    int trainNumber;
    char destination[100];
    Time departure;
    Time arrival;
    CirculationDays days;
    double travelTime;
} Train;

// Doubly Linked List Node (Used for both Stack and Queue)
typedef struct Node
{
    Train data;
    struct Node *next;
    struct Node *prev;
} Node;

// Shared function to read data from the keyboard and calculate the time parameter
Train inputTrainData()
{
    Train t;
    printf("\nEnter Train Number: ");
    scanf("%d", &t.trainNumber);
    getchar(); // Clear newline buffer
    printf("Destination: ");
    scanf("%[^\n]", t.destination);
    printf("Departure (HH MM): ");
    scanf("%d %d", &t.departure.hour, &t.departure.minute);
    printf("Arrival (HH MM): ");
    scanf("%d %d", &t.arrival.hour, &t.arrival.minute);
    printf("Days (1:Daily, 2:Odd, 3:Even): ");
    int d;
    scanf("%d", &d);
    t.days = (CirculationDays)d;

    // Calculate travel time
    int depMins = t.departure.hour * 60 + t.departure.minute;
    int arrMins = t.arrival.hour * 60 + t.arrival.minute;
    if (arrMins < depMins)
        arrMins += 24 * 60;
    t.travelTime = (double)(arrMins - depMins) / 60.0;

    return t;
}

#endif