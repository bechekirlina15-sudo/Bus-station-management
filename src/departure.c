#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>



#include "departure.h"
#include "data.h"
#include "input.h"
#include "list.h"
#include "bus.h"
#include "destination.h"
#include "reservation.h"
#include "ui.h"





///////////////////////////////////////////////////////////////////////////////////////////////////////////
///    Create / Add / Delete departure
///////////////////////////////////////////////////////////////////////////////////////////////////////////

Departure *departure_create(void) {

    // Create departure node
    Departure *node = malloc(sizeof(Departure));
    if (node == NULL) {
        return NULL;
    }
    memset(node, 0, sizeof(*node));

    // we fill our departure structure
    // While making sure all input is valid
    ui_box_header("ADD DEPARTURE", "Fill in the details of the new departure");
    printf("\n");

    // 1/ make sure departure number is in a range and unique
    while (1) {

        node->departure_number = read_int_range("Departure number: ", 1, 99999);

        bool duplicate = list_find(current_departure, node->departure_number) != NULL ||
                         list_find(past_departure, node->departure_number) != NULL;

        if (!duplicate) {
            break;
        }
        ui_inline_error("Departure number already used. Choose a new unique one.");


    }

    // 2/ read destination

    while (1) {
        read_string("Destination (max 63 chars): ", node->destination, sizeof(node->destination));
        if (is_valid_destination(node->destination)) {
            strcpy(node->destination, get_destination_name(node->destination));
            break;
        }
        ui_inline_error("Unknown destination. Choose a valid destination.");
    }

    // 3/Time BEFORE the bus, so we can check whether the bus is free at that time
    //    and it must be in the future
    while (1) {
        node->departure_time = read_time("Departure date & time");
        if (!time_is_past(node->departure_time)) {
            break;
        }
        ui_inline_error("That time has already passed. Enter a future date and time.");
    }

    // 4/ the bus: must exist, be available, and not be used at the same time


   while (1) {
        char chosen_id[BUS_ID_MAX];
        read_string("\n  Bus ID (max 19 chars): ", chosen_id, sizeof(chosen_id));

        if (!find_bus_by_id(chosen_id, &node->assigned_bus)) {
            ui_inline_error("Bus not found. Enter a valid Bus ID.");
            continue;
        }
        if (!bus_is_available_for_slot(chosen_id, node->departure_time, get_destination_duration(node->destination), 0)){
            ui_inline_error("Bus %s is busy at that time. Choose another bus.", chosen_id);
            continue;
        }

        break;
    }





    node->available_seats = node->assigned_bus.bus_capacity;
    node->next = NULL;

    return node;
}





void add_departure(void) {
    Departure *node = departure_create();
    if (node == NULL) {
        ui_error("Out of memory. The departure was not added.");
        return;
    }

    if (!list_insert(&current_departure, node)) {
        ui_error("Could not add departure %d. Nothing was changed.", node->departure_number);
        free(node);
        return;
    }

    char when[TIME_TEXT_MAX];
    format_time(node->departure_time, when, sizeof when);

    printf("\n");
    departure_print_header();
    departure_print(node);
    departure_print_footer();
    ui_success("Departure %d to %s on %s was added (bus %s, %d seats).",
               node->departure_number, node->destination, when,
               node->assigned_bus.bus_id, node->available_seats);
}

// Deletes the departure and its reservations. Returns true if it existed.
bool delete_departure(Departure **head, int departure_number) {
    if (head == NULL) {
        return false;
    }
    if (!list_delete(head, departure_number)) {
        return false;
    }
    remove_reservations_for_departure(departure_number);
    return true;
}

// Worker menu option 2: shows the list, asks, deletes, prints the result
void delete_departure_menu(void) {
    ui_box_header("DELETE DEPARTURE", "Its reservations are cancelled too");

    if (current_departure == NULL) {
        ui_info("There are no departures to delete.");
        return;
    }

    printf("\n");
    print_departure_list(current_departure);
    printf("\n");

    int number = read_int_range("Departure number to delete: ", 1, 99999);

    if (delete_departure(&current_departure, number)) {
        ui_success("Departure %d was deleted.", number);
    } else {
        ui_error("Departure %d was not found. Nothing was deleted.", number);
    }
}
/////////////////////////////////////////////////////////////////////////////////////////////
///           Time related functions
//////////////////////////////////////////////////////////////////////////////////////////////

int time_compare(Time a, Time b) {
    if (a.year != b.year) {
        return (a.year < b.year) ? -1 : 1;
    }
    if (a.month != b.month) {
        return (a.month < b.month) ? -1 : 1;
    }
    if (a.day != b.day) {
        return (a.day < b.day) ? -1 : 1;
    }
    if (a.hours != b.hours) {
        return (a.hours < b.hours) ? -1 : 1;
    }
    if (a.minutes != b.minutes) {
        return (a.minutes < b.minutes) ? -1 : 1;
    }
    return 0;
}



// Reads the clock and returns it as our Time struct
Time time_now(void) {
    Time now = {0};

    time_t raw = time(NULL);
    struct tm *lt = localtime(&raw);
    if (lt == NULL) {
        return now;     // all zeros -> every real date counts as "future"
    }

    now.year    = lt->tm_year + 1900;
    now.month   = lt->tm_mon + 1;
    now.day     = lt->tm_mday;
    now.hours   = lt->tm_hour;
    now.minutes = lt->tm_min;
    return now;
}

// True if t is now or earlier
bool time_is_past(Time t) {
    return time_compare(t, time_now()) <= 0;
}

// Writes t as "05/12/2026 08:05" (the same format everywhere in the program)
void format_time(Time t, char *out, int size) {
    snprintf(out, size, "%02d/%02d/%04d %02d:%02d",
             t.day, t.month, t.year, t.hours, t.minutes);
}






// function gets get time in seconds
// then loads it to our time struct
// then checks are current departure list
// and move to past departures , the departures that have allready leaft :0
void update_departure(void) {
    Time now = time_now();
    if (now.year == 0) {
        return;         // clock not readable, don't move anything
    }

    Departure *prev = NULL;
    Departure *curr = current_departure;
    while (curr != NULL) {
        Departure *next = curr->next;   //save it before we change curr->next

        if (time_compare(curr->departure_time, now) < 0) {

            // unlink curr from current_departure
            if (prev == NULL) {
                current_departure = next;
            } else {
                prev->next = next;
            }
            curr->next = NULL;

            remove_reservations_for_departure(curr->departure_number);

            // put it in past_departure at the front
            if (!list_insert(&past_departure, curr)) {
                curr->next = past_departure;
                past_departure = curr;
            }
        } else {
            prev = curr;                // only advance prev when we keep the node
        }
        curr = next;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////
/////          Display i guess
///////////////////////////////////////////////////////////////////////////////////////////////////////

bool departure_is_full(Departure *departure) {
    if (departure == NULL) {
        return true;
    }
    return departure->available_seats <= 0;
}

// Width of each column of the departures table
static const int DEP_COLS[] = { 6, 16, 16, 10, 10 };
#define DEP_COL_COUNT 5

// Prints the top of the table and the column names
void departure_print_header(void) {
    ui_table_rule(DEP_COLS, DEP_COL_COUNT, UI_TOP);
    ui_table_cell("No.",         DEP_COLS[0], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Destination", DEP_COLS[1], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Date & Time", DEP_COLS[2], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Bus ID",      DEP_COLS[3], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Free seats",  DEP_COLS[4], ANSI_YELLOW ANSI_BOLD);
    ui_table_end_row();
    ui_table_rule(DEP_COLS, DEP_COL_COUNT, UI_MIDDLE);
}

// Prints one row. Free seats: green = plenty, yellow = less than 25% left, red = FULL
void departure_print(const Departure *d) {
    if (d == NULL) {
        return;
    }

    char number[16], when[TIME_TEXT_MAX], seats[16];
    snprintf(number, sizeof number, "%d", d->departure_number);
    format_time(d->departure_time, when, sizeof when);

    const char *seat_color = ANSI_GREEN;
    if (d->available_seats <= 0) {
        snprintf(seats, sizeof seats, "FULL");
        seat_color = ANSI_RED ANSI_BOLD;
    } else {
        snprintf(seats, sizeof seats, "%d/%d", d->available_seats, d->assigned_bus.bus_capacity);
        if (d->available_seats * 4 < d->assigned_bus.bus_capacity) {
            seat_color = ANSI_YELLOW;
        }
    }

    ui_table_cell(number,              DEP_COLS[0], ANSI_BOLD);
    ui_table_cell(d->destination,      DEP_COLS[1], NULL);
    ui_table_cell(when,                DEP_COLS[2], NULL);
    ui_table_cell(d->assigned_bus.bus_id, DEP_COLS[3], NULL);
    ui_table_cell(seats,               DEP_COLS[4], seat_color);
    ui_table_end_row();
}

// Prints the bottom line of the table (call it after the last row)
void departure_print_footer(void) {
    ui_table_rule(DEP_COLS, DEP_COL_COUNT, UI_BOTTOM);
}

// Whole table: header, every row, footer
void print_departure_list(Departure *head) {
    departure_print_header();
    Departure *current = head;
    while (current != NULL) {
        departure_print(current);
        current = current->next;
    }
    departure_print_footer();
}

void print_ordered_departure_list(Departure **head) {
    if (head == NULL) {
        print_departure_list(NULL);
        return;
    }
    list_sort_by_time(head);
    print_departure_list(*head);
}


/////  Hado menu options!!!

void display_all(void) {
    ui_box_header("ALL DEPARTURES", "Every upcoming departure");

    if (current_departure == NULL) {
        ui_info("There are no upcoming departures.");
        return;
    }

    printf("\n");
    print_departure_list(current_departure);
    ui_success("%d departure(s) displayed.", list_length(current_departure));
}


void display_by_time(void) {
    ui_box_header("DEPARTURES BY TIME", "From the earliest to the latest");

    if (current_departure == NULL) {
        ui_info("There are no upcoming departures.");
        return;
    }

    printf("\n");
    print_ordered_departure_list(&current_departure);
    ui_success("%d departure(s) displayed, sorted by time.", list_length(current_departure));
}


///////////////////////////////////////////////////////////////////////////////////////////////////
////       Handeling departure files
///////////////////////////////////////////////////////////////////////////////////////////////


// Departure load
void load_departures(const char *path, Departure **head) {
    if (path == NULL || head == NULL) {
        return;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        ui_log_warning("Could not open %s (%s).", path, strerror(errno));
        return;
    }

    char line[256];
    int line_no = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_no++;
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        Departure *node = malloc(sizeof(Departure));
        if (node == NULL) {
            ui_log_warning("Out of memory while loading %s.", path);
            break;
        }
        memset(node, 0, sizeof(*node));

        char bus_id[BUS_ID_MAX] = "";
        if (sscanf(line, "%d;%63[^;];%d;%d;%d;%d;%d;%19[^;];%d",
                   &node->departure_number,
                   node->destination,
                   &node->departure_time.year,
                   &node->departure_time.month,
                   &node->departure_time.day,
                   &node->departure_time.hours,
                   &node->departure_time.minutes,
                   bus_id,
                   &node->available_seats) != 9) {
            ui_log_warning("%s line %d: expected 9 fields, line skipped", path, line_no);
            free(node);
            continue;
        }

        // date / time / seats in range
        if (node->departure_number < 1 ||
            node->departure_time.month < 1 || node->departure_time.month > 12 ||
            node->departure_time.day < 1 || node->departure_time.day > 31 ||
            node->departure_time.hours < 0 || node->departure_time.hours >= 24 ||
            node->departure_time.minutes < 0 || node->departure_time.minutes >= 60 ||
            node->available_seats < 0) {
            ui_log_warning("%s line %d: invalid number/date/time/seats, line skipped",
                    path, line_no);
            free(node);
            continue;
        }

        // destination must exist
        if (!is_valid_destination(node->destination)) {
            ui_log_warning("%s line %d: unknown destination '%s', line skipped",
                    path, line_no, node->destination);
            free(node);
            continue;
        }

        // bus must exist, this also fills struct
        if (!find_bus_by_id(bus_id, &node->assigned_bus)) {
            ui_log_warning("%s line %d: unknown bus '%s', line skipped",
                    path, line_no, bus_id);
            free(node);
            continue;
        }

        // can't have more free seats than the bus has seats duhh
        if (node->available_seats > node->assigned_bus.bus_capacity) {
            ui_log_warning("%s line %d: %d seats but bus %s has only %d, line skipped",
                    path, line_no, node->available_seats, bus_id,
                    node->assigned_bus.bus_capacity);
            free(node);
            continue;
        }

        node->next = NULL;
        if (!list_insert(head, node)) {
            ui_log_warning("%s line %d: duplicate departure %d, line skipped",
                    path, line_no, node->departure_number);
            free(node);
        }
    }

    fclose(file);
}




void save_departures(const char *path, Departure *head) {
    if (path == NULL) {
        return;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        ui_log_warning("Could not write %s (%s).", path, strerror(errno));
        return;
    }

    Departure *current = head;
    while (current != NULL) {
        fprintf(file, "%d;%s;%d;%d;%d;%d;%d;%s;%d\n",
                current->departure_number,
                current->destination,
                current->departure_time.year,
                current->departure_time.month,
                current->departure_time.day,
                current->departure_time.hours,
                current->departure_time.minutes,
                current->assigned_bus.bus_id,
                current->available_seats);
        current = current->next;
    }

    fclose(file);
}
