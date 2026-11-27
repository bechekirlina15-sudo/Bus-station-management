#ifndef INPUT_H
#define INPUT_H

#include "departure.h"
#include <stdbool.h>


void clear_input_buffer(void);
int read_int(const char *prompt);
int read_int_range(const char *prompt, int min, int max);
void read_string(const char *prompt, char *buffer, int size);
Time read_time(const char *prompt);

#endif
