#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>   // tolower
#include <time.h>

#include "departure.h"
#include "station.h"
#include "list.h"
#include "input.h"
#include "ui.h"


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
        ui_error("Departure %d was not found.", id);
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


//  moved time_is_past() to departure.c to be used by add_departure

///////////////////////////////////////////////////////////////////////////////////////////////
///     Now the actual station.c functions
//////////////////////////////////////////////////////////////////////////////////////////////



//heyyy my part hold modify time search distination and display statistic so yea



// Modify the time of a departure for worker only!
void modify_time(Departure *head)
{
    ui_box_header("MODIFY DEPARTURE TIME", "Move a departure to a new date and time");

    if (head == NULL) {
        ui_info("There are no departures in the system.");
        return;
    }

    printf("\n");
    print_departure_list(head);
    printf("\n");

    Departure *d = ask_and_find(head);   // asks for the ID, prints "not found" itself
    if (d == NULL)
        return;

    // Show the current date and time, with this forma--> 05/12/2026 08:05
    char old_text[TIME_TEXT_MAX];
    format_time(d->departure_time, old_text, sizeof old_text);
    printf(ANSI_DIM "\n  Current date & time: " ANSI_RESET ANSI_BOLD "%s\n" ANSI_RESET, old_text);

    // Ask for the new time until it is not in the past
    //   1) not in the past
    //   2) the bus has no other departure overlapping that slot

    Time new_time;
    while (1) {
        new_time = read_time("New departure date & time");

        if (time_is_past(new_time)) {
            ui_inline_error("That time is in the past. Try again.");
            continue;
        }

        if (!bus_is_available_for_slot(d->assigned_bus.bus_id, new_time,
                                       get_destination_duration(d->destination),
                                       d->departure_number)) {
            ui_inline_error("Bus %s already has a departure at that time. Try again.", d->assigned_bus.bus_id);
            continue;
        }
        break;
    }




    d->departure_time = new_time;

    char new_text[TIME_TEXT_MAX];
    format_time(new_time, new_text, sizeof new_text);

    printf("\n");
    departure_print_header();
    departure_print(d);
    departure_print_footer();
    ui_success("Departure %d was moved from %s to %s.", d->departure_number, old_text, new_text);
}



// Search departures by ID (worker) or by destination (client)
// filter: 1 = by ID  filter: 2 = by destination, anything else ---> ask the user
void search_departure(Departure *head, int choice)
{
    ui_box_header("SEARCH DEPARTURE", (choice == 2) ? "Type a destination (or part of it)" : NULL);

    if (head == NULL) {
        ui_info("There are no departures to search.");
        return;
    }

    if (choice != 1 && choice != 2) {
        printf(ANSI_YELLOW ANSI_BOLD "\n  Search by\n\n" ANSI_RESET);
        ui_option(1, "Departure ID");
        ui_option(2, "Destination");
        choice = read_int_range("Your choice: ", 1, 2);
    }
    printf("\n");

    if (choice == 1) {
        // Search ONE departure by its ID
        Departure *d = ask_and_find(head);
        if (d == NULL)
            return;

        printf("\n");
        departure_print_header();
        departure_print(d);
        departure_print_footer();
        ui_success("Departure %d found.", d->departure_number);
    }
    else {
        // Search ALL departures whose destination contains the text typed
        char query[DEST_NAME_MAX];
        read_string("Destination: ", query, sizeof query);

        int found = 0;                                   // number of matches
        for (Departure *cur = head; cur != NULL; cur = cur->next) {
            if (contains_ignore_case(cur->destination, query)) {
                if (found == 0) {
                    printf("\n");
                    departure_print_header();            // header printed once, before the first match
                }
                departure_print(cur);
                found++;
            }
        }

        if (found == 0) {
            ui_error("No departure found for \"%s\".", query);
        } else {
            departure_print_footer();
            ui_success("%d departure(s) found for \"%s\".", found, query);
        }
    }
}


//display statictics :)

//it's helps the worker

// Statistics for the worker: overall totals + a summary per destination
void display_statistics(Departure **head)
{
    ui_box_header("STATION STATISTICS", "Seats and occupancy of the upcoming departures");

    if (head == NULL || *head == NULL) {
        ui_info("There are no departures, so there are no statistics yet.");
        return;
    }

    // One entry per destination. At most n destinations (if every departure
    // goes somewhere different). calloc = malloc that fills with zeros,
    // so every counter starts at 0.
    int n = list_length(*head);
    DestinationStat *stats = calloc(n, sizeof *stats);
    if (stats == NULL) {
        ui_error("Out of memory. The statistics could not be computed.");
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

    // Overall summary, in a box
    double occupancy = (capacity > 0) ? 100.0 * reserved / capacity : 0.0;
    char bar[128];
    ui_progress_bar(bar, sizeof bar, occupancy, 20);

    printf("\n");
    ui_box_open(ANSI_CYAN);
    ui_box_line(ANSI_CYAN, ANSI_YELLOW ANSI_BOLD "Overview");
    ui_box_line(ANSI_CYAN, " ");
    ui_box_line(ANSI_CYAN, "Departures       : " ANSI_BOLD "%d", total);
    ui_box_line(ANSI_CYAN, "Full departures  : " ANSI_RED ANSI_BOLD "%d", full);
    ui_box_line(ANSI_CYAN, "Total seats      : " ANSI_BOLD "%d", capacity);
    ui_box_line(ANSI_CYAN, "Reserved seats   : " ANSI_BOLD "%d", reserved);
    ui_box_line(ANSI_CYAN, "Free seats       : " ANSI_GREEN ANSI_BOLD "%d", capacity - reserved);
    ui_box_line(ANSI_CYAN, "Occupancy        : " ANSI_GREEN "%s" ANSI_RESET " %.1f%%", bar, occupancy);
    ui_box_close(ANSI_CYAN);

    // Per destination, in a table
    const int cols[] = { 16, 10, 10, 10, 9 };
    printf(ANSI_MAGENTA ANSI_BOLD "\n  Per destination\n" ANSI_RESET);
    ui_table_rule(cols, 5, UI_TOP);
    ui_table_cell("Destination", cols[0], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Departures",  cols[1], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Reserved",    cols[2], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Capacity",    cols[3], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Occupancy",   cols[4], ANSI_YELLOW ANSI_BOLD);
    ui_table_end_row();
    ui_table_rule(cols, 5, UI_MIDDLE);

    for (int i = 0; i < count; i++) {
        char deps[16], res[16], cap[16], occ[16];
        snprintf(deps, sizeof deps, "%d", stats[i].departures);
        snprintf(res,  sizeof res,  "%d", stats[i].reserved);
        snprintf(cap,  sizeof cap,  "%d", stats[i].capacity);
        snprintf(occ,  sizeof occ,  "%.1f%%",
                 stats[i].capacity > 0 ? 100.0 * stats[i].reserved / stats[i].capacity : 0.0);

        ui_table_cell(stats[i].name, cols[0], ANSI_BOLD);
        ui_table_cell(deps, cols[1], NULL);
        ui_table_cell(res,  cols[2], NULL);
        ui_table_cell(cap,  cols[3], NULL);
        ui_table_cell(occ,  cols[4], ANSI_GREEN);
        ui_table_end_row();
    }
    ui_table_rule(cols, 5, UI_BOTTOM);

    ui_success("Statistics computed for %d departure(s) to %d destination(s).", total, count);

    free(stats);
}


