/*
 * station.h — The features: one function per menu option (1 to 9).
 *
 * Each op_ function talks to the user (via input.h), calls the list
 * functions to do the work, and prints the result or an error message.
 *
 * Depends on: departure.h, list.h, input.h
 */
#ifndef STATION_H
#define STATION_H

#include "departure.h"

void op_add_departure(Departure **head);          // 1. number must be unique
void op_delete_departure(Departure **head);       // 2. check it exists first
void op_modify_time(Departure *head);             // 3. find by number, change time
void op_search_destination(Departure *head);      // 4. show all matching departures
void op_reserve_seat(Departure *head);            // 5. available-- if available > 0
void op_cancel_reservation(Departure *head);      // 6. available++ if available < capacity
void op_display_all(Departure *head);             // 7. table of every departure
void op_display_by_time(Departure **head);        // 8. sort, then display
void op_display_statistics(Departure *head);      // 9. totals + fully booked count

#endif
