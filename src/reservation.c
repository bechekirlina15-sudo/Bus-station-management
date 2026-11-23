
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reservation.h"
#include "list.h"

/* current_departure is defined in another file */
extern Departure *current_departure;

/* Temporary linked list for client feedback */
static Request *feedback_head = NULL;


/* 1. Reserve a seat */

void reserve_seat(void)
{
    int number;
    Departure *departure;

    printf("Enter departure number: ");
    scanf("%d", &number);

    departure = list_find(current_departure, number);

    if (departure == NULL)
    {
        printf("Departure not found.\n");
        return;
    }

    if (departure->available_seats <= 0)
    {
        printf("No available seats.\n");
        return;
    }

    departure->available_seats--;

    printf("Reservation successful!\n");
}


/* 2. Cancel a reservation */

void cancel_reservation(void)
{
    int number;
    Departure *departure;

    printf("Enter departure number: ");
    scanf("%d", &number);

    departure = list_find(current_departure, number);

    if (departure == NULL)
    {
        printf("Departure not found.\n");
        return;
    }

    if (departure->available_seats >=
        departure->assigned_bus.bus_capacity)
    {
        printf("No reservation to cancel.\n");
        return;
    }

    departure->available_seats++;

    printf("Reservation cancelled successfully!\n");
}


/* 3. Display departure statistics */

void display_statistics(void)
{
    Departure *current = current_departure;

    int total_capacity = 0;
    int total_available = 0;
    int total_occupied = 0;
    int full_departures = 0;

    if (current == NULL)
    {
        printf("No departures available.\n");
        return;
    }

    printf("\n===== DEPARTURE STATISTICS =====\n");

    while (current != NULL)
    {
        int capacity = current->assigned_bus.bus_capacity;
        int available = current->available_seats;
        int occupied = capacity - available;

        total_capacity += capacity;
        total_available += available;
        total_occupied += occupied;

        printf("\nDeparture number: %d\n",
               current->departure_number);

        printf("Destination: %s\n", current->destination);
        printf("Total seats: %d\n", capacity);
        printf("Occupied seats: %d\n", occupied);
        printf("Available seats: %d\n", available);

        if (available == 0)
        {
            printf("Status: FULL\n");
            full_departures++;
        }
        else
        {
            printf("Status: AVAILABLE\n");
        }

        current = current->next;
    }

    printf("\n===== GENERAL STATISTICS =====\n");

    printf("Total capacity: %d\n", total_capacity);
    printf("Total occupied seats: %d\n", total_occupied);
    printf("Total available seats: %d\n", total_available);
    printf("Fully booked departures: %d\n", full_departures);
}


/* 4. Add client feedback */

void add_feed_back(void)
{
    Request *new_request;
    Request *current;

    new_request = malloc(sizeof(Request));

    if (new_request == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter request ID: ");
    scanf("%d", &new_request->request_id);

    printf("\nRequest type:\n");
    printf("1 - New destination\n");
    printf("2 - More departures\n");
    printf("Enter request type: ");
    scanf("%d", &new_request->request_type);

    if (new_request->request_type != 1 &&
        new_request->request_type != 2)
    {
        printf("Invalid request type.\n");
        free(new_request);
        return;
    }

    printf("Enter destination: ");
    scanf(" %99[^\n]", new_request->destination);

    if (new_request->request_type == 2)
    {
        printf("Enter number of requested departures: ");
        scanf("%d", &new_request->number_of_departures);

        if (new_request->number_of_departures <= 0)
        {
            printf("Invalid number of departures.\n");
            free(new_request);
            return;
        }
    }
    else
    {
        new_request->number_of_departures = 0;
    }

    new_request->next = NULL;

    if (feedback_head == NULL)
    {
        feedback_head = new_request;
    }
    else
    {
        current = feedback_head;

        while (current->next != NULL)
        {
            current = current->next;
        }

        current->next = new_request;
    }

    printf("Feedback added successfully!\n");
}
