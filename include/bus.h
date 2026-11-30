#ifndef BUS_H
#define BUS_H

#include <stdbool.h>

#define BUS_ID_MAX 20

// One bus = one node of the buses linked list
// (moved here from departure.h)
// File format, one bus per line:  BUS-01;45;1
//   it follows this format id;capacity;availability (1 = available, 0 = not)
typedef struct Bus {
    char bus_id[BUS_ID_MAX];
    int bus_capacity;
    int bus_availability;
    struct Bus *next;
} Bus;

typedef struct Time Time;

// Read every "id;capacity;availability" line of FILE_BUSES into the global list `buses`
void load_buses(void);

// Write the global list `buses` back to FILE_BUSES (the list is NOT freed)
void save_buses(void);

// Look for a bus by its ID.
// If found, a copy of the bus is written in *out (with out->next = NULL).
// Returns true if the bus exists, false otherwise.
// NOTE: the caller checks out->bus_availability itself (departure.c already does).
bool find_bus_by_id(const char *id, Bus *out);

// Worker option 8: ask for ID, capacity and availability, reject a duplicate ID
void add_bus(void);

// Worker option 10: ask for an ID, print the bus and every current departure using it
void search_bus(void);

bool bus_is_available_for_slot(const char *bus_id, Time start_time,
                               int duration_minutes, int skip_departure_num);

// Updates bus availability across past and current departures and syncs
// each current departure's local copy of its assigned bus.
void update_bus_availability(void);

// Free every node of `buses` and set it to NULL
void free_buses(void);

void delete_bus(void);

#endif
