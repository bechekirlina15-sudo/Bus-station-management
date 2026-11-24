/* src/data.c */
#include "data.h"
#include <stddef.h>

Departure *current_departure = NULL;
Departure *past_departure = NULL;
Bus *buses = NULL;[cite: 2]
Destination *destinations = NULL;
Reservation *reservations = NULL;

char current_username[64] = "";
char user_status[20] = "";
