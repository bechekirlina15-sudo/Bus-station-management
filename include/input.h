/*
 * input.h — Safe keyboard input helpers.
 *
 * Every function keeps asking until the user types something valid,
 * so the rest of the program never deals with bad input.
 *
 * Depends on: departure.h (for the Time type)
 */
#ifndef INPUT_H
#define INPUT_H

#include "departure.h"

/* Show prompt, read a whole integer. Re-ask on invalid input. */
int read_int(const char *prompt);

/* Same as read_int but also enforces min <= value <= max. */
int read_int_range(const char *prompt, int min, int max);

/* Show prompt, read a line of text into buffer (max size-1 chars),
   remove the trailing '\n'. Re-ask if the line is empty. */
void read_string(const char *prompt, char *buffer, int size);

/* Show prompt, read a time in HH:MM format. Re-ask until time_is_valid(). */
Time read_time(const char *prompt);

#endif
