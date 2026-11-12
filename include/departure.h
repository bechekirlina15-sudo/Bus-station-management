#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>

typedef struct {
    int bus_number;
    int bus_capacity;
} Bus;

// Departure node struct for the linked list
typedef struct Departure {
    int departure_number;
    char destination[100];
    char departure_time[20]; //handeled by input
    Bus assigned_bus;
    int available_seats;
    struct Departure *next;
} Departure;

/* Create a new departure node (allocates memory and initializes fields) */
Departure *departure_create(
    int departure_number,
    char destination[100],
    char departure_time[20],
    Bus assigned_bus
);

void delete_departure(Departure **head, int departure_number);

/* Calls departure_create and inserts the node into the linked list */
void add_departure(
    Departure **head,
    int departure_number,
    char destination[100],
    char departure_time[20],
    Bus assigned_bus
);

/* Prints the ASCII table header */
void departure_print_header(void);

/* Prints a single departure row */
void departure_print(const Departure *d);

/* Traverses and prints the entire list of departures */
void print_departure_list(Departure *head);

/* Sorts the list chronologically by time and prints it */
void print_ordered_departure_list(Departure **head);

/* Checks if a departure has zero available seats left */
bool departure_is_full(Departure *departure);

#endif

