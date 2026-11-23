#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>
#include <stdio.h>

//add time, date struct
//time compare function

typedef struct {
    int year;
    int month;
    int day;
    int hours;
    int minutes;
} Time;

typedef struct {
    char bus_id[20];
    int bus_capacity;
    int bus_availability;
} Bus;

// Departure node struct for the linked list
typedef struct Departure {
    int departure_number;
    char destination[100];
    Time departure_time; //handeled by input
    Bus assigned_bus;
    int available_seats;
    struct Departure *next;
} Departure;

/* Create a new departure node (allocates memory and initializes fields) */
Departure *departure_create(
    int departure_number,
    char destination[100],
    Time departure_time,
    Bus assigned_bus,
    int available_seats
);

void delete_departure(Departure **head, int departure_number);

/* Calls departure_create and inserts the node into the linked list */
void add_departure(
    Departure **head,
    int departure_number,
    char destination[100],
    Time departure_time,
    Bus assigned_bus,
    int available_seats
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

int time_compare(Time a,Time b);

/* In departure.h */
void Load_departures(const char *path, Departure **head);

void save_departures(const char *path, Departure *head);

#endif