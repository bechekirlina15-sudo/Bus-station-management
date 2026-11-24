#ifndef DEPARTURE_H
#define DEPARTURE_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    int year;
    int month;
    int day;
    int hours;
    int minutes;
} Time;

typedef struct {
    char bus_id[20];
    int bus_capacity;
    int bus_availability;
} Bus;

typedef struct Departure {
    int departure_number;
    char destination[100];
    Time departure_time;
    Bus assigned_bus;
    int available_seats;
    struct Departure *next;
} Departure;

Departure *departure_create(void);
void add_departure(void);
void delete_departure(Departure **head, int departure_number);
void delete_departure_menu(void);
int time_compare(Time a, Time b);
bool departure_is_full(Departure *departure);
void departure_print_header(void);
void departure_print(const Departure *d);
void print_departure_list(Departure *head);
void print_ordered_departure_list(Departure **head);
void Load_departures(const char *path, Departure **head);
void save_departures(const char *path, Departure *head);



void display_all(void);
void display_by_time(void);
void update_departure(void);
#endif
