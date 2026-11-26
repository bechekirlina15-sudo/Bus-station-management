
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "departure.h"
#include "bus.h"
#include "data.h"
#include "input.h"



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
        perror(FILE_BUSES);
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
            fprintf(stderr, "%s line %d: expected 3 fields, line skipped\n", FILE_BUSES, line_no);
            continue;
        }

        if (capacity < 1 || (availability != 0 && availability != 1)) {
            fprintf(stderr, "%s line %d: invalid capacity/availability, line skipped\n",
                    FILE_BUSES, line_no);
            continue;
        }

        if (find_bus_node(id) != NULL) {
            fprintf(stderr, "%s line %d: duplicate bus '%s', line skipped\n",
                    FILE_BUSES, line_no, id);
            continue;
        }

        Bus *node = malloc(sizeof(Bus));
        if (node == NULL) {
            perror("Failed to allocate Bus node");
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
        perror(FILE_BUSES);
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
    char id[BUS_ID_MAX];
    read_string("Bus ID (max 19 chars, no ';'): ", id, sizeof(id));

    if (!is_valid_bus_id(id)) {
        printf("Invalid bus ID (it can't be empty or contain ';').\n");
        return;
    }
    if (find_bus_node(id) != NULL) {
        printf("Bus %s already exists.\n", id);
        return;
    }

    Bus *node = malloc(sizeof(Bus));
    if (node == NULL) {
        perror("Failed to allocate Bus node");
        return;
    }
    memset(node, 0, sizeof(*node));

    strcpy(node->bus_id, id);
    node->bus_capacity = read_int_range("Capacity (seats, 1-200): ", 1, 200);
    node->bus_availability = read_int_range("Available? (1 = yes, 0 = no): ", 0, 1);
    append_bus(node);

    printf("Bus %s added.\n", node->bus_id);
}

// Worker option 10
void search_bus(void)
{
    if (buses == NULL) {
        printf("No buses in the system.\n");
        return;
    }

    char id[BUS_ID_MAX];
    read_string("Bus ID: ", id, sizeof(id));

    Bus *bus = find_bus_node(id);
    if (bus == NULL) {
        printf("Bus %s not found.\n", id);
        return;
    }

    printf("\nBus ID       : %s\n", bus->bus_id);
    printf("Capacity     : %d seats\n", bus->bus_capacity);
    printf("Availability : %s\n\n", bus->bus_availability ? "available" : "not available");

    // Every current departure that uses this bus
    int found = 0;
    for (Departure *cur = current_departure; cur != NULL; cur = cur->next) {
        if (strcmp(cur->assigned_bus.bus_id, bus->bus_id) == 0) {
            if (found == 0) {
                departure_print_header();   // header printed once, before the first match
            }
            departure_print(cur);
            found++;
        }
    }

    if (found == 0) {
        printf("No departure uses bus %s.\n", bus->bus_id);
    } else {
        printf("%d departure(s) use bus %s.\n", found, bus->bus_id);
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Update / Free
/////////////////////////////////////////////////////////////////////////////////////////////////////



/* Converts a Time struct into a timestamp in seconds, or (time_t)-1 on failure */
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



/* Returns true if current real time is inside [start, start + duration_minutes) */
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

/* Returns true if bus_id has no overlapping departure in [start_time, start_time + duration_minutes).
   Pass skip_departure_num = 0 when creating a new departure, or the departure's own number when editing. */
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

/* Past departures are finished, so set their buses to available (1) directly */
static void update_buses_for_past_departures(void)
{
    for (Departure *d = past_departure; d != NULL; d = d->next) {
        Bus *bus = find_bus_node(d->assigned_bus.bus_id);
        if (bus != NULL) {
            bus->bus_availability = 1;
        }
    }
}

/* Current/scheduled departures: unavailable (0) if currently inside [start, start + duration),
   otherwise available (1) */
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

/* Copies updated bus capacity and availability into each current departure's assigned_bus copy */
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

void delete_bus(){
    printf("done");
};
