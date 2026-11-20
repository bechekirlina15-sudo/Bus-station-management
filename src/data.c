/* src/data.c */
#include "data.h"
#include <stddef.h>

Departure *current_departure = NULL;[cite: 2]
Departure *past_departure = NULL;[cite: 2]
Bus *buses = NULL;[cite: 2]
Destination *destinations = NULL;[cite: 2]

char current_username[64] = "";
char user_status[20] = "";[cite: 3]