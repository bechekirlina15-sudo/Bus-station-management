/*
 * station.c — The 9 features of the bus station.
 */
#include <stdio.h>
#include <string.h>

#include "station.h"
#include "list.h"
#include "input.h"
#include "reservation.h"

void op_add_departure(Departure **head)
{
    // TODO: 1. read number; if list_find() finds it -> error, return.
    //       2. read destination, time, capacity (> 0), available (0..capacity).
    //       3. departure_create(...); check NULL.
    //       4. list_insert(head, node); print confirmation.
    (void) head;
}

void op_delete_departure(Departure **head)
{
    // TODO: read number; if list_delete() returns false -> "not found".
    (void) head;
}

void op_modify_time(Departure *head)
{
    // TODO: read number; d = list_find(); if NULL -> error;
    //       else d->time = read_time(...).
    (void) head;
}

void op_search_destination(Departure *head)
{
    // TODO: read a destination; traverse the list and print every match.
    //       Decide as a team: exact match (strcmp) or case-insensitive?
    //       (For case-insensitive, compare tolower() of each char from <ctype.h>.)
    //       Print a message if nothing matched.
    (void) head;
}

void op_reserve_seat(Departure *head)
{
    // TODO: find by number; if available > 0 -> available--, else "bus is full".
    (void) head;
}

void op_cancel_reservation(Departure *head)
{
    // TODO: find by number; if available < capacity -> available++,
    //       else "no reservation to cancel".
    (void) head;
}

void op_display_all(Departure *head)
{
    // TODO: if empty -> message; else departure_print_header()
    //       then departure_print() for each node.
    (void) head;
}

void op_display_by_time(Departure **head)
{
    // TODO: list_sort_by_time(head); then op_display_all(*head).
    (void) head;
}

void op_display_statistics(Departure *head)
{
    // TODO: one traversal computing:
    //       - total departures      (or list_length)
    //       - total available seats (sum of available)
    //       - fully booked buses    (count of departure_is_full)
    (void) head;
}
//the search by ID should happen before calling reservation_reserve()

/* Reserve a seat for a specific departure */
void op_reserve_seat(Departure *head)
{
    int number;
    Departure *departure;
    ReservationResult result;

    // Ask the user for the departure number
    printf("Enter departure ID: ");
    scanf("%d", &number);

    // Search for the departure in the linked list
    departure = list_find(head, number);

    // Check if the departure exists
    if (departure == NULL)
    {
        printf("Departure not found.\n");
        return;
    }

    // Try to reserve a seat
    result = reservation_reserve(departure);

    if (result == RESERVATION_OK)
    {
        printf("Reservation successful!\n");
        printf("Available seats: %d\n", departure->available_seats);
    }
    else if (result == RESERVATION_FAIL)
    {
        printf("No available seats for this departure.\n");
    }
    else
    {
        printf("Invalid departure.\n");
    }
}

