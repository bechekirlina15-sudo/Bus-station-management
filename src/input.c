/*
 * input.c — Keyboard input helpers.
 *
 * Tip: read every line with fgets() and then parse it with sscanf().
 * Mixing scanf("%d") and fgets() leaves '\n' in the buffer and causes bugs.
 */
#include <stdio.h>
#include <string.h>

#include "input.h"

int read_int(const char *prompt)
{
    // TODO: loop { printf(prompt); fgets(line); if sscanf(line, "%d", &x) == 1 return x; }
    (void) prompt;
    return 0;
}

int read_int_range(const char *prompt, int min, int max)
{
    // TODO: call read_int() in a loop until min <= value <= max.
    (void) prompt; (void) min; (void) max;
    return 0;
}

void read_string(const char *prompt, char *buffer, int size)
{
    // TODO: fgets(buffer, size, stdin), strip '\n' with strcspn, re-ask if empty.
    (void) prompt;
    if (size > 0)
    {
        buffer[0] = '\0';
    }
}

Time read_time(const char *prompt)
{
    // TODO: fgets a line, sscanf(line, "%d:%d", &t.hour, &t.minute) == 2,
    //       and time_is_valid(t); otherwise re-ask.
    (void) prompt;
    Time t = {0, 0};
    return t;
}
