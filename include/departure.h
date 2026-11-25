#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>
#include <stdio.h>

#include "bus.h"
#include "destination.h"

typedef struct {
    int year;
    int month;
    int day;
    int hours;
    int minutes;
} Time;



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
bool departure_is_full(Departure *departure);
void departure_print_header(void);
void departure_print(const Departure *d);
void print_departure_list(Departure *head);
void print_ordered_departure_list(Departure **head);
void load_departures(const char *path, Departure **head);
void save_departures(const char *path, Departure *head);
bool bus_busy_at(const char *bus_id, Time when, int ignore_number); 



void display_all(void);
void display_by_time(void);
void update_departure(void);
#endif
