#ifndef RESERVATION_H
#define RESERVATION_H

#include "login.h"       // MAX_LOGIN_LEN
#include "departure.h"   // Departure

// one reservation = one user + one departure + how many seats he took
// in the file it's stored as "username;departure_number;seats"
typedef struct Reservation {
    char username[MAX_LOGIN_LEN];   // who reserved
    int  departure_number;          // which departure (same number as list_find uses)
    int  seats;                     // how many seats
    struct Reservation *next;
} Reservation;

//declaration of the functions

// files
void load_reservation(const char *path);
void save_reservation(const char *path);

// client
void reserve_seat(Departure *head);
void cancel_reservation(Departure *head);
void show_my_reservations(Departure *head);

// worker
void show_all_reservations(void);
void remove_reservations_for_departure(int number);

// at quit
void free_reservations(void);

#endif
