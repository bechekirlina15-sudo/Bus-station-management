#ifndef RESERVATION_H
#define RESERVATION_H

#include "departure.h"

    /*
    * reservation.h — Seat reservation logic for ONE departure.
    *
    * RULE: no printf / scanf here. These functions only change the seat
    * counter and return a result; station.c talks to the user.
    *
    * Depends on: departure.h
    */

    
typedef enum {
    RESERVATION_OK, // Reservation successful
    RESERVATION_FAIL, //Reservation failed:no seats available
    RESERVATION_INVALID //Reservation failed:invalid departure
} ReservationResult;
/* available-- if available > 0 */
ReservationResult reservation_reserve(Departure *departure);


/* available++ if available < capacity */
ReservationResult reservation_cancel(Departure *departure);
#endif /* RESERVATION_H */







/* Structure for storing client requests */
typedef struct Request {
    int request_id;
    int request_type;  // 1: New destination, 2: More departures
    char destination[100];
    int number_of_departures;
    struct Request *next;
} Request;

/* Add a new client request */
void add_feedback(Request **head, int request_id,
                  int request_type, char destination[100],
                  int number_of_departures);
