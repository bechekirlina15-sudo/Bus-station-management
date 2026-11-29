#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>
#include <stdio.h>




typedef struct Time{
    int year;
    int month;
    int day;
    int hours;
    int minutes;
} Time;

#include "bus.h"
#include "destination.h"



typedef struct Departure {
    int departure_number;
    char destination[DEST_NAME_MAX];
    Time departure_time;
    Bus assigned_bus;
    int available_seats;
    struct Departure *next;
} Departure;

Departure *departure_create(void);
void add_departure(void);
bool delete_departure(Departure **head, int departure_number);
void delete_departure_menu(void);
int time_compare(Time a, Time b);

// current local date & time no secs
Time time_now(void);

// True if t is now or earlier
bool time_is_past(Time t);

// writes t as "05/12/2026 08:05" into out
#define TIME_TEXT_MAX 32
void format_time(Time t, char *out, int size);


bool departure_is_full(Departure *departure);
void departure_print_header(void);
void departure_print(const Departure *d);
void departure_print_footer(void);
void print_departure_list(Departure *head);
void print_ordered_departure_list(Departure **head);
void load_departures(const char *path, Departure **head);
void save_departures(const char *path, Departure *head);



void display_all(void);
void display_by_time(void);
void update_departure(void);
#endif
