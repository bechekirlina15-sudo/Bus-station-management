
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#include "departure.h"
#include "bus.h"
#include "data.h"
#include "input.h"
#include "ui.h"
#include "list.h"



/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Helper functions for buses only!
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Returns a ptr to the node with this ID, or NULL if not found
static Bus *find_bus_node(const char *id)
{
    if (id == NULL) {
        return NULL;
    }
    for (Bus *cur = buses; cur != NULL; cur = cur->next) {
        if (strcmp(cur->bus_id, id) == 0) {
            return cur;
        }
    }
    return NULL;
}

// Appends a node at the end of the list, so the file order is kept
static void append_bus(Bus *node)
{
    node->next = NULL;

    if (buses == NULL) {
        buses = node;
        return;
    }

    Bus *tail = buses;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
}

// The ; is the separator in the file, so an ID can't contain it (same rule as logins)
static bool is_valid_bus_id(const char *id)
{
    if (id == NULL || id[0] == '\0') {
        return false;
    }
    if (strchr(id, ';') != NULL) {
        return false;
    }
    return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Load / Save
/////////////////////////////////////////////////////////////////////////////////////////////////////

void load_buses(void)
{
    FILE *file = fopen(FILE_BUSES, "r");
    if (file == NULL) {
        ui_log_warning("Could not open %s (%s).", FILE_BUSES, strerror(errno));
        return;
    }

    char line[256];
    int line_no = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_no++;
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        char id[BUS_ID_MAX];
        int capacity = 0;
        int availability = 0;

        // Handles only lines that follow the format "BUS-01;45;1"
        if (sscanf(line, "%19[^;];%d;%d", id, &capacity, &availability) != 3) {
            ui_log_warning("%s line %d: expected 3 fields, line skipped", FILE_BUSES, line_no);
            continue;
        }

        if (capacity < 1 || (availability != 0 && availability != 1)) {
            ui_log_warning("%s line %d: invalid capacity/availability, line skipped",
                    FILE_BUSES, line_no);
            continue;
        }

        if (find_bus_node(id) != NULL) {
            ui_log_warning("%s line %d: duplicate bus '%s', line skipped",
                    FILE_BUSES, line_no, id);
            continue;
        }

        Bus *node = malloc(sizeof(Bus));
        if (node == NULL) {
            ui_log_warning("Out of memory while loading %s.", FILE_BUSES);
            break;
        }
        memset(node, 0, sizeof(*node));

        strcpy(node->bus_id, id);
        node->bus_capacity = capacity;
        node->bus_availability = availability;
        append_bus(node);
    }

    fclose(file);
}

void save_buses(void)
{
    FILE *file = fopen(FILE_BUSES, "w");
    if (file == NULL) {
        ui_log_warning("Could not write %s (%s).", FILE_BUSES, strerror(errno));
        return;
    }

    for (Bus *cur = buses; cur != NULL; cur = cur->next) {
        fprintf(file, "%s;%d;%d\n", cur->bus_id, cur->bus_capacity, cur->bus_availability);
    }

    fclose(file);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Find
/////////////////////////////////////////////////////////////////////////////////////////////////////

bool find_bus_by_id(const char *id, Bus *out)
{
    Bus *node = find_bus_node(id);
    if (node == NULL) {
        return false;
    }

    if (out != NULL) {
        *out = *node;      // copy the whole struct
        out->next = NULL;  // the copy must not point into the buses list
    }
    return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Menu options (worker)
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Worker option 8
void add_bus(void)
{
    ui_box_header("ADD BUS", "Register a new bus in the fleet");
    printf("\n");

    char id[BUS_ID_MAX];
    read_string("Bus ID (max 19 chars, no ';'): ", id, sizeof(id));

    if (!is_valid_bus_id(id)) {
        ui_error("Invalid bus ID: it can't be empty or contain ';'. The bus was not added.");
        return;
    }
    if (find_bus_node(id) != NULL) {
        ui_error("Bus %s already exists. The bus was not added.", id);
        return;
    }

    Bus *node = malloc(sizeof(Bus));
    if (node == NULL) {
        ui_error("Out of memory. The bus was not added.");
        return;
    }
    memset(node, 0, sizeof(*node));

    strcpy(node->bus_id, id);
    node->bus_capacity = read_int_range("Capacity (seats, 1-200): ", 1, 200);
    node->bus_availability = read_int_range("Available? (1 = yes, 0 = no): ", 0, 1);
    append_bus(node);

    ui_success("Bus %s was added: %d seats, %s.", node->bus_id, node->bus_capacity,
               node->bus_availability ? "available" : "not available");
}

// Worker option 10
void search_bus(void)
{
    ui_box_header("SEARCH BUS", "Bus details and the departures that use it");

    if (buses == NULL) {
        ui_info("There are no buses in the system.");
        return;
    }

    printf("\n");
    char id[BUS_ID_MAX];
    read_string("Bus ID: ", id, sizeof(id));

    Bus *bus = find_bus_node(id);
    if (bus == NULL) {
        ui_error("Bus %s was not found.", id);
        return;
    }

    // Bus card
    printf("\n");
    ui_box_open(ANSI_CYAN);
    ui_box_line(ANSI_CYAN, ANSI_YELLOW ANSI_BOLD "Bus %s", bus->bus_id);
    ui_box_line(ANSI_CYAN, " ");
    ui_box_line(ANSI_CYAN, "Capacity     : " ANSI_BOLD "%d seats", bus->bus_capacity);
    ui_box_line(ANSI_CYAN, "Availability : %s",
                bus->bus_availability ? ANSI_GREEN ANSI_BOLD "available"
                                      : ANSI_RED ANSI_BOLD "not available");
    ui_box_close(ANSI_CYAN);

    // Every current departure that uses this bus
    int found = 0;
    for (Departure *cur = current_departure; cur != NULL; cur = cur->next) {
        if (strcmp(cur->assigned_bus.bus_id, bus->bus_id) == 0) {
            if (found == 0) {
                printf(ANSI_MAGENTA ANSI_BOLD "\n  Departures using this bus\n" ANSI_RESET);
                departure_print_header();   // header printed once, before the first match
            }
            departure_print(cur);
            found++;
        }
    }

    if (found == 0) {
        ui_success("Bus %s found. No upcoming departure uses it.", bus->bus_id);
    } else {
        departure_print_footer();
        ui_success("Bus %s found. %d upcoming departure(s) use it.", bus->bus_id, found);
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Update / Free
/////////////////////////////////////////////////////////////////////////////////////////////////////



// Converts a time struct into a timestamp in seconds
static time_t make_timestamp(Time t)
{
    struct tm tm_info = {0};
    tm_info.tm_year  = t.year - 1900;
    tm_info.tm_mon   = t.month - 1;
    tm_info.tm_mday  = t.day;
    tm_info.tm_hour  = t.hours;
    tm_info.tm_min   = t.minutes;
    tm_info.tm_sec   = 0;
    tm_info.tm_isdst = -1;
    return mktime(&tm_info);
}



// Returns true if current real time is inside [start, start + duration_minutes]
static bool is_bus_currently_on_trip(Time start, int duration_minutes)
{
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return false;
    }

    time_t trip_start = make_timestamp(start);
    if (trip_start == (time_t)-1) {
        return false;
    }

    time_t trip_end = trip_start + (time_t)duration_minutes * 60;
    return (now >= trip_start && now < trip_end);
}

// Returns true if bus_id has no overlapping departure in [start_time, start_time + duration_minutes]

bool bus_is_available_for_slot(const char *bus_id, Time start_time,
                               int duration_minutes, int skip_departure_num)
{
    if (bus_id == NULL || bus_id[0] == '\0') {
        return false;
    }

    time_t check_start = make_timestamp(start_time);
    if (check_start == (time_t)-1) {
        return false;
    }
    time_t check_end = check_start + (time_t)duration_minutes * 60;

    for (Departure *d = current_departure; d != NULL; d = d->next) {
        if (d->departure_number == skip_departure_num) {
            continue;
        }
        if (strcmp(d->assigned_bus.bus_id, bus_id) != 0) {
            continue;
        }

        time_t trip_start = make_timestamp(d->departure_time);
        if (trip_start == (time_t)-1) {
            continue;
        }
        int trip_minutes = get_destination_duration(d->destination);
        time_t trip_end = trip_start + (time_t)trip_minutes * 60;

        if (check_start < trip_end && check_end > trip_start) {
            return false;
        }
    }

    return true;
}

// Past departures are finished so set their buses to available aka 1
static void update_buses_for_past_departures(void)
{
    for (Departure *d = past_departure; d != NULL; d = d->next) {
        Bus *bus = find_bus_node(d->assigned_bus.bus_id);
        if (bus != NULL) {
            bus->bus_availability = 1;
        }
    }
}

// Current/scheduled departures: unavailable -> 0 if currently inside [start, start + duration]
 //  otherwise available -> 1
static void update_buses_for_current_departures(void)
{
    for (Departure *d = current_departure; d != NULL; d = d->next) {
        Bus *bus = find_bus_node(d->assigned_bus.bus_id);
        if (bus == NULL) {
            continue;
        }

        int duration_minutes = get_destination_duration(d->destination);
        if (is_bus_currently_on_trip(d->departure_time, duration_minutes)) {
            bus->bus_availability = 0;
        } else {
            bus->bus_availability = 1;
        }
    }
}

// Copies updated bus capacity and availability into each current departure's assigned_bus copy
static void sync_current_departure_buses(void)
{
    for (Departure *d = current_departure; d != NULL; d = d->next) {
        Bus *bus = find_bus_node(d->assigned_bus.bus_id);
        if (bus == NULL) {
            continue;
        }

        d->assigned_bus.bus_capacity = bus->bus_capacity;
        d->assigned_bus.bus_availability = bus->bus_availability;
        d->assigned_bus.next = NULL;
    }
}

void update_bus_availability(void)
{
    update_buses_for_past_departures();
    update_buses_for_current_departures();
    sync_current_departure_buses();
}

void free_buses(void)
{
    Bus *cur = buses;
    while (cur != NULL) {
        Bus *next = cur->next;
        free(cur);
        cur = next;
    }
    buses = NULL;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Delete (worker option 9)
/////////////////////////////////////////////////////////////////////////////////////////////////////

// How many departures of this list use this bus
static int count_departures_using_bus(Departure *head, const char *bus_id)
{
    int count = 0;
    for (Departure *d = head; d != NULL; d = d->next) {
        if (strcmp(d->assigned_bus.bus_id, bus_id) == 0) {
            count++;
        }
    }
    return count;
}

// Table of every bus: ID | Capacity | Status | Upcoming departures
static void print_bus_table(void)
{
    const int cols[] = { 12, 8, 13, 10 };

    ui_table_rule(cols, 4, UI_TOP);
    ui_table_cell("Bus ID",     cols[0], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Capacity",   cols[1], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Status",     cols[2], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Departures", cols[3], ANSI_YELLOW ANSI_BOLD);
    ui_table_end_row();
    ui_table_rule(cols, 4, UI_MIDDLE);

    for (Bus *b = buses; b != NULL; b = b->next) {
        char capacity[16], used[16];
        snprintf(capacity, sizeof capacity, "%d", b->bus_capacity);
        snprintf(used, sizeof used, "%d", count_departures_using_bus(current_departure, b->bus_id));

        ui_table_cell(b->bus_id, cols[0], ANSI_BOLD);
        ui_table_cell(capacity,  cols[1], NULL);
        ui_table_cell(b->bus_availability ? "available" : "not available", cols[2],
                      b->bus_availability ? ANSI_GREEN : ANSI_RED);
        ui_table_cell(used,      cols[3], NULL);
        ui_table_end_row();
    }
    ui_table_rule(cols, 4, UI_BOTTOM);
}

// Worker option 9: delete a bus
void delete_bus(void)
{
    ui_box_header("DELETE BUS", "A bus used by an upcoming departure can't be deleted");

    if (buses == NULL) {
        ui_info("There are no buses in the system.");
        return;
    }

    printf("\n");
    print_bus_table();
    printf("\n");

    char id[BUS_ID_MAX];
    read_string("Bus ID to delete: ", id, sizeof(id));

    Bus *bus = find_bus_node(id);
    if (bus == NULL) {
        ui_error("Bus %s was not found. Nothing was deleted.", id);
        return;
    }

    // 1) Still used by upcoming departures -> refuse and show them
    int upcoming = count_departures_using_bus(current_departure, bus->bus_id);
    if (upcoming > 0) {
        printf(ANSI_MAGENTA ANSI_BOLD "\n  Upcoming departures using bus %s\n" ANSI_RESET, bus->bus_id);
        departure_print_header();
        for (Departure *d = current_departure; d != NULL; d = d->next) {
            if (strcmp(d->assigned_bus.bus_id, bus->bus_id) == 0) {
                departure_print(d);
            }
        }
        departure_print_footer();
        ui_error("Bus %s is used by %d upcoming departure(s). Delete those departures "
                 "first. The bus was not deleted.", bus->bus_id, upcoming);
        return;
    }

    // 2) Ask before deleting
    int past = count_departures_using_bus(past_departure, bus->bus_id);
    if (past > 0) {
        printf(ANSI_YELLOW "\n  ! %d past departure(s) used this bus. They will be removed\n"
               "    from the history too.\n" ANSI_RESET, past);
    }
    printf("\n");
    if (read_int_range("Delete this bus? (1 = yes, 0 = no): ", 0, 1) == 0) {
        ui_info("You went back. Bus %s was not deleted.", bus->bus_id);
        return;
    }

    // 3) Remove the past departures that used it
    Departure *d = past_departure;
    while (d != NULL) {
        Departure *next = d->next;                // saved before d is freed
        if (strcmp(d->assigned_bus.bus_id, bus->bus_id) == 0) {
            list_delete(&past_departure, d->departure_number);
        }
        d = next;
    }

    // 4) Unlink the bus from the list and free it
    char deleted_id[BUS_ID_MAX];
    strcpy(deleted_id, bus->bus_id);              // keep the name for the message

    if (buses == bus) {
        buses = bus->next;                        // it was the first node
    } else {
        Bus *prev = buses;
        while (prev->next != bus) {
            prev = prev->next;
        }
        prev->next = bus->next;
    }
    free(bus);

    if (past > 0) {
        ui_success("Bus %s was deleted, with %d past departure(s) from the history.",
                   deleted_id, past);
    } else {
        ui_success("Bus %s was deleted.", deleted_id);
    }
}
