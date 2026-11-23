#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "station.h"
#include "list.h"
#include "input.h"

//heyyy my part hold modify time search distination and display statistic so yea

 // modify time
void modify_time(Departure *head)
{
    if (head == NULL) {
        printf("No departures in the system.\n");
        return;
        // if no departures availaible "which is almost impossible"
    }

    int id = read_int("Enter departure ID: ");
    Departure *d = list_find(head, id);
    // here we'll search which departure the client need

    if (d == NULL) {
        printf("Departure %d not found.\n", id);
        return;
        // if we did't find it
    }

    printf("Current time: %d:%d\n", d->time.hour, d->time.minute);
    //if we find it we display time "current"

    Time new_time = read_time("Enter new departure time (HH:MM): ");
    // ask for new time
    d->time = new_time;
    //change it

    printf("Time updated.\n");
    //informe user that the time is updated
    departure_print_header();
    departure_print(d);
    //and displaay
}

//search departure

void search_departure(Departure *head, int choice)
{
    if (head == NULL) {
        printf("No departures.\n");
        return;
        //if we dont have departures
    }

    //Ask the user which search he wants (only if no valid choice was given)
    if (choice != 1 && choice != 2) {
        printf("Search by:\n");
        printf("  1. Departure ID\n");
        printf("  2. Destination\n");
        choice = read_int_range("Your choice: ", 1, 2);
    }

    if (choice == 1) {
        //Worker: search ONE departure by its ID
        Departure *d = ask_and_find(head);
        //we search here in out list for departure
        if (d == NULL)
        //if we didin't find it
            return;

        departure_print_header();
        departure_print(d);
        //if we find we'll display
    }
    else {
        // Client: search ALL departures going to a destination
        char query[DEST_NAME_MAX];
        read_string("Destination: ", query, sizeof query);   // name typed by the client

        int found = 0;                                       // number of matches
        for (Departure *cur = head; cur != NULL; cur = cur->next) {
            if (contains_ignore_case(cur->destination, query)) {
                if (found == 0)
                    departure_print_header();                //header printed once, before the first match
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

void display_statistics(Departure **head)
{
    if (*head == NULL) {
        printf("No departures.\n");
        return;
        //always check if there is no departures
    }

    int n = list_length(*head);
    DestinationStat *stats = calloc(n, sizeof *stats);
    // another func like malloc ,we can use it instead
    if (stats == NULL) {
        printf("Out of memory.\n");
        return;
        // if the pointer stat doesn't point to any destination so...
    }

    int count = 0, total = 0, full = 0, capacity = 0, reserved = 0;
    // initlize the variables that we need in desplay statistic

    for (Departure *cur = *head; cur != NULL; cur = cur->next) {
        total++;
        capacity += cur->capacity;
        reserved += cur->reserved;
        //here we start calculate the total depatrures ,capacity of each,reserved seats "to know which departure we need to add bus.."
        if (departure_is_full(cur))
            full++;
            //chech if departure is full

        DestinationStat *s = find_stat(stats, count, cur->destination);
        // if its full we will check for anothr availbaile one
        if (s == NULL) {
            s = &stats[count++];
            strncpy(s->name, cur->destination, DEST_NAME_MAX - 1);
            // here mean we did't find and we have a serious problem , the worker need to check
        }
        s->departures++;
        s->capacity += cur->capacity;
        s->reserved += cur->reserved;
    }
// prints the recap of statistics

    printf("Departures      : %d\n", total);
    printf("Full departures : %d\n", full);
    printf("Total seats     : %d\n", capacity);
    printf("Reserved seats  : %d\n", reserved);
    printf("Free seats      : %d\n", capacity - reserved);
    if (capacity > 0)
        printf("Occupancy       : %.1f%%\n", 100.0 * reserved / capacity);

    printf("\nPer destination:\n");
    for (int i = 0; i < count; i++)
        printf("  %-20s %d departure(s), %d/%d reserved\n",
               stats[i].name, stats[i].departures,
               stats[i].reserved, stats[i].capacity);

    free(stats);
}


