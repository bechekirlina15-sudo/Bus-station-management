#ifndef DESTINATION_H
#define DESTINATION_H

#include <stdbool.h>

// Same value as in station.h (guarded so both headers can be included together)
#ifndef DEST_NAME_MAX
#define DEST_NAME_MAX 64
#endif

// One destination = one node of the destinations linked list
// File format, one destination per line:  Oran;270
//                                         name;duration (min)
typedef struct Destination {
    char name[DEST_NAME_MAX];
    int duration;
    struct Destination *next;
} Destination;

// Read every "name;distance" line of FILE_DESTINATIONS into the global list `destinations`
void load_destination(void);

// Write the global list `destinations` back to FILE_DESTINATIONS (the list is NOT freed)
void save_destination(void);

// True if a destination with this name exists.
// The compare ignores upper/lower case, so "oran" matches "Oran".
bool is_valid_destination(const char *name);

// makes sure dest name is put togethor hhhhh uppercase and all
const char *get_destination_name(const char *name);

int get_destination_duration(const char *dest_name);

// Worker option 9: ask for a name and a distance, reject a duplicate name
void add_destination(void);

// Free every node of `destinations` and set it to NULL
void free_destinations(void);

void delete_destination(void); 

#endif
