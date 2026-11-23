
#ifndef RESERVATION_H
#define RESERVATION_H

#include "departure.h"

/* Client menu functions */
void reserve_seat(void);
void cancel_reservation(void);
void display_statistics(void);
void add_feed_back(void);

/* Client feedback structure */
typedef struct Request
{
    int request_id;
    int request_type;
    char destination[100];
    int number_of_departures;
    struct Request *next;
} Request;

#endif
