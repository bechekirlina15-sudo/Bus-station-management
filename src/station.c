#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>   // tolower
#include <time.h>

#include "departure.h"
#include "station.h"
#include "list.h"
#include "input.h"


//////////////////////////////////////////////////////////////////////////////////////////////////
//    Some static helper funcs for station.c
///////////////////////////////////////////////////////////////////////////////////////////////

// Seats already booked on a departure
static int seats_reserved(const Departure *d)
{
    return d->assigned_bus.bus_capacity - d->available_seats;
}

// Asks for an ID and returns the departure, or NULL (prints a message)
static Departure *ask_and_find(Departure *head)
{
    int id = read_int("Enter departure ID: ");
    Departure *d = list_find(head, id);
    if (d == NULL)
        printf("Departure %d not found.\n", id);
    return d;
}

// Copies src into dst in lower case
static void to_lower_copy(char *dst, const char *src, size_t size)
{
    size_t i;
    for (i = 0; src[i] != '\0' && i < size - 1; i++)
        dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

// True if query appears anywhere in text, ignoring case ("ora" matches "Oran")
static bool contains_ignore_case(const char *text, const char *query)
{
    char t[DEST_NAME_MAX], q[DEST_NAME_MAX];
    to_lower_copy(t, text, sizeof t);
    to_lower_copy(q, query, sizeof q);
    return strstr(t, q) != NULL;
}

// Returns the stats entry for this destination, or NULL if it's not in the table yet
static DestinationStat *find_stat(DestinationStat *stats, int count, const char *name)
{
    for (int i = 0; i < count; i++)
        if (strcmp(stats[i].name, name) == 0)
            return &stats[i];
    return NULL;
}

// True if t is now or earlier
static bool time_is_past(Time t)
{
    time_t now = time(NULL);
    struct tm *n = localtime(&now);

    if (n == NULL)
    {
        return false;
    }

    int ny = n->tm_year + 1900, nm = n->tm_mon + 1;

    if (t.year    != ny)          return t.year    < ny;
    if (t.month   != nm)          return t.month   < nm;
    if (t.day     != n->tm_mday)  return t.day     < n->tm_mday;
    if (t.hours   != n->tm_hour)  return t.hours   < n->tm_hour;
    return t.minutes <= n->tm_min;
}


///////////////////////////////////////////////////////////////////////////////////////////////
///     Now the actual station.c functions
//////////////////////////////////////////////////////////////////////////////////////////////



//heyyy my part hold modify time search distination and display statistic so yea



// Modify the time of a departure for worker only!
void modify_time(Departure *head)
{
    if (head == NULL) {
        printf("No departures in the system.\n");
        return;
    }

    Departure *d = ask_and_find(head);   // asks for the ID, prints "not found" itself
    if (d == NULL)
        return;

    // Show the current date and time, with this forma--> 05/12/2026 08:05
    printf("Current time: %02d/%02d/%d %02d:%02d\n",
           d->departure_time.day, d->departure_time.month, d->departure_time.year,
           d->departure_time.hours, d->departure_time.minutes);

    // Ask for the new time until it is not in the past
    Time new_time;
    while (1) {
        new_time = read_time("Enter the new departure date and time:");
        if (!time_is_past(new_time))
            break;
        printf("That time is invalid, it is in the past. Try again.\n");


        if (!bus_is_available_for_slot(d->assigned_bus.bus_id, new_time, get_destination_duration(d->destination), d->departure_number)) {
            printf("Bus %s already has a departure at that time. Try again.\n", d->assigned_bus.bus_id);
            continue;
        }
        break;
    }
    d->departure_time = new_time;

    printf("Time updated.\n");
    departure_print_header();
    departure_print(d);
}



// Search departures by ID (worker) or by destination (client)
// filter: 1 = by ID  filter: 2 = by destination, anything else ---> ask the user
void search_departure(Departure *head, int choice)
{
    if (head == NULL) {
        printf("No departures.\n");
        return;
    }

    if (choice != 1 && choice != 2) {
        printf("Search by:\n");
        printf("  1. Departure ID\n");
        printf("  2. Destination\n");
        choice = read_int_range("Your choice: ", 1, 2);
    }

    if (choice == 1) {
        // Search ONE departure by its ID
        Departure *d = ask_and_find(head);
        if (d == NULL)
            return;

        departure_print_header();
        departure_print(d);
    }
    else {
        // Search ALL departures whose destination contains the text typed
        char query[DEST_NAME_MAX];
        read_string("Destination: ", query, sizeof query);

        int found = 0;                                   // number of matches
        for (Departure *cur = head; cur != NULL; cur = cur->next) {
            if (contains_ignore_case(cur->destination, query)) {
                if (found == 0)
                    departure_print_header();            // header printed once, before the first match
                departure_print(cur);
                found++;
            }
        }

        if (found == 0)
            printf("No departure found for \"%s\".\n", query);
        else
            printf("%d departure(s) found.\n", found);
    }
}


//display statictics :)

//it's helps the worker

// Statistics for the worker: overall totals + a summary per destination
void display_statistics(Departure **head)
{
    if (head == NULL || *head == NULL) {
        printf("No departures.\n");
        return;
    }

    // One entry per destination. At most n destinations (if every departure
    // goes somewhere different). calloc = malloc that fills with zeros,
    // so every counter starts at 0.
    int n = list_length(*head);
    DestinationStat *stats = calloc(n, sizeof *stats);
    if (stats == NULL) {
        printf("Out of memory.\n");
        return;
    }

    int count = 0;      // destinations stored in stats so far
    int total = 0, full = 0, capacity = 0, reserved = 0;

    for (Departure *cur = *head; cur != NULL; cur = cur->next) {
        int bus_seats   = cur->assigned_bus.bus_capacity;
        int seats_taken = seats_reserved(cur);

        // Overall totals
        total++;
        capacity += bus_seats;
        reserved += seats_taken;
        if (departure_is_full(cur))
            full++;

        // Look for this destination in the table
        DestinationStat *s = find_stat(stats, count, cur->destination);
        if (s == NULL) {
            // First departure we see for this destination: add a new entry
            s = &stats[count++];
            strncpy(s->name, cur->destination, DEST_NAME_MAX - 1);
        }
        s->departures++;
        s->capacity += bus_seats;
        s->reserved += seats_taken;
    }

    // Overall summary
    printf("Departures      : %d\n", total);
    printf("Full departures : %d\n", full);
    printf("Total seats     : %d\n", capacity);
    printf("Reserved seats  : %d\n", reserved);
    printf("Free seats      : %d\n", capacity - reserved);
    if (capacity > 0)
        printf("Occupancy       : %.1f%%\n", 100.0 * reserved / capacity);

    // Per destination
    printf("\nPer destination:\n");
    for (int i = 0; i < count; i++)
        printf("  %-20s %d departure(s), %d/%d reserved\n",
               stats[i].name, stats[i].departures,
               stats[i].reserved, stats[i].capacity);

    free(stats);
}


