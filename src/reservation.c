
/* reservation.c includes seat reservation logic for ONE departure */

#include "reservation.h"
#include <stdlib.h>
#include <string.h>


/* Reserve one seat if there are available seats */
ReservationResult reservation_reserve(Departure *departure)
{
    // Check if the departure is valid
    if (departure == NULL)
    {
        return RESERVATION_INVALID;
    }

    // Check if there are available seats
    if (departure->available_seats <= 0)
    {
        return RESERVATION_FAIL;
    }

    // Reserve one seat
    departure->available_seats--;

    return RESERVATION_OK;
}


/* Cancel a reservation and make one seat available again */
ReservationResult reservation_cancel(Departure *departure)
{
    // Check if the departure is valid
    if (departure == NULL)
    {
        return RESERVATION_INVALID;
    }

    // Check if the bus is already at its total capacity
    if (departure->available_seats >= departure->assigned_bus.bus_capacity)
    {
        return RESERVATION_FAIL;
    }

    // Make one seat available again
    departure->available_seats++;

    return RESERVATION_OK;
}




/* Add a new request from a client */
void add_feedback(Request **head, int request_id,
                  int request_type, char destination[100],
                  int number_of_departures)
{
    Request *new_request;
    Request *current;

    // Allocate memory for the new request
    new_request = malloc(sizeof(Request));

    if (new_request == NULL)
    {
        return;
    }

    // Initialize the request information
    new_request->request_id = request_id;
    new_request->request_type = request_type;
    strcpy(new_request->destination, destination);
    new_request->number_of_departures = number_of_departures;
    new_request->next = NULL;

    // Insert the request into the linked list
    if (*head == NULL)
    {
        *head = new_request;
    }
    else
    {
        current = *head;

        while (current->next != NULL)
        {
            current = current->next;
        }

        current->next = new_request;
    }
}

