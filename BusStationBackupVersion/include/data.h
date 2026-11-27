/* include/data.h */
#ifndef DATA_H
#define DATA_H

#include "departure.h"
#include "station.h"
#include "bus.h"
#include "destination.h"
#include "login.h"
#include "reservation.h"


#define FILE_BUSES              "files/info/buses.txt"
#define FILE_CURRENT_DEPARTURES "files/info/current_departures.txt"
#define FILE_DESTINATIONS       "files/info/destinations.txt"
#define FILE_OLD_DEPARTURES     "files/info/old_departures.txt"
#define FILE_RESERVATIONS       "files/info/reservation.txt"
#define FILE_FEEDBACK           "files/info/feedback.txt"

#define FILE_PASS_CLIENT        "files/login/client_login.txt"
#define FILE_PASS_WORKER        "files/login/worker_login.txt"

extern Departure *current_departure;
extern Departure *past_departure;
extern Bus *buses;
extern Destination *destinations;
extern Reservation *reservations;

extern char current_username[MAX_LOGIN_LEN];
extern char user_status[20];

#endif
