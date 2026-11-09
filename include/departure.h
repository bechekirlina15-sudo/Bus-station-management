/*
 * departure.h — The data: what a departure IS.
 *
 * Defines the Time and Departure types (the linked-list node)
 * and small helpers that work on ONE departure or ONE time.
 *
 * Depends on: nothing (bottom layer).
 */
#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>

#define MAX_DEST 50   // max length of a destination name (incl. '\0')

/* A clock time, e.g. 14:30 */
typedef struct
{
    int hour;    // 0 - 23
    int minute;  // 0 - 59
} Time;

/* One node of the singly linked list */
typedef struct Departure
{
    int  number;                  // unique departure number (the "key")
    char destination[MAX_DEST];
    Time time;                    // departure time
    int  capacity;                // total seats on the bus
    int  available;               // seats still free (0 <= available <= capacity)
    struct Departure *next;       // next node, NULL at the end of the list
} Departure;

/* ---------- Departure helpers ---------- */

/* Allocate a new node with malloc, fill its fields, set next = NULL.
   Returns NULL if malloc fails. */
Departure *departure_create(int number, const char *destination, Time time,
                            int capacity, int available);

/* Print the column titles for a table of departures. */
void departure_print_header(void);

/* Print one departure as a single table row. */
void departure_print(const Departure *d);

/* True if this bus has no free seats left. */
bool departure_is_full(const Departure *d);

/* ---------- Time helpers ---------- */

/* Returns <0 if a is earlier than b, 0 if equal, >0 if a is later. */
int time_compare(Time a, Time b);

/* True if hour is 0-23 and minute is 0-59. */
bool time_is_valid(Time t);

#endif
