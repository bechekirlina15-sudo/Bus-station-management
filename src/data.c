/* src/data.c */
#include "data.h"
#include <stddef.h>

Departure *current_departure = NULL;
Departure *past_departure = NULL;
Bus *buses = NULL;
Destination *destinations = NULL;
Reservation *reservations = NULL;

char current_username[MAX_LOGIN_LEN] = "";
char user_status[20] = "";
