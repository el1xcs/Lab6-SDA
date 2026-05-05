#ifndef TRAIN_H
#define TRAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum
{
    DAILY = 1,
    ODD,
    EVEN
} CirculationDays;

// nested for time management
typedef struct
{
    int hour;
    int minute;
} Time;

// main struct
typedef struct
{
    int trainNumber;
    char destination[100];
    Time departure;
    Time arrival;
    CirculationDays days;
    double travelTime;
} Train;

// doubly linked list, easier to move
typedef struct Node
{
    Train data;        // actual payload
    struct Node *next; // pointer to next node
    struct Node *prev; // pointer to previous node
} Node;

Train inputTrainData()
{
    Train t;
    printf("\nEnter Train Number: ");
    scanf("%d", &t.trainNumber);
    getchar();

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

    // calculate the travel time
    int depMins = t.departure.hour * 60 + t.departure.minute;
    int arrMins = t.arrival.hour * 60 + t.arrival.minute;

    // for overflow of hour (go next day)
    if (arrMins < depMins)
        arrMins += 24 * 60;

    // store as hours
    t.travelTime = (double)(arrMins - depMins) / 60.0;

    return t;
}

#endif