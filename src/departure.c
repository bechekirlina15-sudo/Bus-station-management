/*
 * departure.c — Implementation of the single-departure and time helpers.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "departure.h"

Departure *departure_create(int number, const char *destination, Time time,
                            int capacity, int available)
{
    // TODO: malloc a Departure, check for NULL,
    //       copy the fields (use strncpy for destination and make sure it ends with '\0'),
    //       set next = NULL, return the new node.
    (void) number; (void) destination; (void) time;
    (void) capacity; (void) available;
    return NULL;
}

void departure_print_header(void)
{
    // TODO: print column titles, e.g.
    //       "No.   Destination          Time   Capacity  Available"
}

void departure_print(const Departure *d)
{
    // TODO: print one row aligned with the header.
    //       Tip: "%02d:%02d" prints time as 08:05.
    (void) d;
}

bool departure_is_full(const Departure *d)
{
    // TODO: return true when no seats are available.
    (void) d;
    return false;
}

int time_compare(Time a, Time b)
{
    // TODO: compare hours first, then minutes.
    //       Tip: converting both to minutes since midnight makes it one subtraction.
    (void) a; (void) b;
    return 0;
}

bool time_is_valid(Time t)
{
    // TODO: check 0 <= hour <= 23 and 0 <= minute <= 59.
    (void) t;
    return false;
}
