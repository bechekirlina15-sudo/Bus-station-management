#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "destination.h"
#include "data.h"    // destinations, FILE_DESTINATIONS
#include "input.h"   // read_int_range, read_string


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Helper functions for destinations only!
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Case-insensitive compare: true if a and b are the same text ignoring upper/lower case
// (we write our own because strcasecmp is not standard C)
static bool same_name_ignore_case(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return false;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';   // both strings must end at the same time
}

// Returns a ptr to the node with this name (ignoring case), or NULL if not found
static Destination *find_destination_node(const char *name)
{
    if (name == NULL) {
        return NULL;
    }
    for (Destination *cur = destinations; cur != NULL; cur = cur->next) {
        if (same_name_ignore_case(cur->name, name)) {
            return cur;
        }
    }
    return NULL;
}

// Appends a node at the end of the list, so the file order is kept
static void append_destination(Destination *node)
{
    node->next = NULL;

    if (destinations == NULL) {
        destinations = node;
        return;
    }

    Destination *tail = destinations;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Load / Save
/////////////////////////////////////////////////////////////////////////////////////////////////////

void load_destination(void)
{
    FILE *file = fopen(FILE_DESTINATIONS, "r");
    if (file == NULL) {
        perror(FILE_DESTINATIONS);
        return;
    }

    char line[256];
    int line_no = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line_no++;
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        char name[DEST_NAME_MAX];
        int duration = 0;

        // Handles only lines that follow the format "Oran;270"
        // (%63[^;] keeps spaces, so "Tizi Ouzou" works)
        if (sscanf(line, "%63[^;];%d", name, &duration) != 2) {
            fprintf(stderr, "%s line %d: expected 2 fields, line skipped\n",
                    FILE_DESTINATIONS, line_no);
            continue;
        }

        if (duration < 1) {
            fprintf(stderr, "%s line %d: invalid distance, line skipped\n",
                    FILE_DESTINATIONS, line_no);
            continue;
        }

        if (find_destination_node(name) != NULL) {
            fprintf(stderr, "%s line %d: duplicate destination '%s', line skipped\n",
                    FILE_DESTINATIONS, line_no, name);
            continue;
        }

        Destination *node = malloc(sizeof(Destination));
        if (node == NULL) {
            perror("Failed to allocate Destination node");
            break;
        }
        memset(node, 0, sizeof(*node));

        strcpy(node->name, name);
        node->duration = duration;
        append_destination(node);
    }

    fclose(file);
}

void save_destination(void)
{
    FILE *file = fopen(FILE_DESTINATIONS, "w");
    if (file == NULL) {
        perror(FILE_DESTINATIONS);
        return;
    }

    for (Destination *cur = destinations; cur != NULL; cur = cur->next) {
        fprintf(file, "%s;%d\n", cur->name, cur->duration);
    }

    fclose(file);
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Check
/////////////////////////////////////////////////////////////////////////////////////////////////////

bool is_valid_destination(const char *name)
{
    return find_destination_node(name) != NULL;
}

const char *get_destination_name(const char *name)
{
    Destination *node = find_destination_node(name);
    return (node != NULL) ? node->name : NULL;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Menu option (worker)
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Worker option 9
void add_destination(void)
{
    char name[DEST_NAME_MAX];
    read_string("Destination name (max 63 chars, no ';'): ", name, sizeof(name));

    // The ; is the separator in the file, so a name can't contain it
    if (strchr(name, ';') != NULL) {
        printf("A destination name can't contain ';'.\n");
        return;
    }
    if (find_destination_node(name) != NULL) {
        printf("Destination %s already exists.\n", name);
        return;
    }

    Destination *node = malloc(sizeof(Destination));
    if (node == NULL) {
        perror("Failed to allocate Destination node");
        return;
    }
    memset(node, 0, sizeof(*node));

    strcpy(node->name, name);
    node->duration = read_int_range("Duration (minutes, 1-10000): ", 1, 10000);
    append_destination(node);

    printf("Destination %s added.\n", node->name);
}


/* Returns destination duration/distance value for a destination name, or 0 if not found */
int get_destination_duration(const char *dest_name)
{
    if (dest_name == NULL) {
        return 0;
    }

    for (Destination *d = destinations; d != NULL; d = d->next) {
        if (strcmp(d->name, dest_name) == 0) {
            return d->duration;
        }
    }

    return 0;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Free
/////////////////////////////////////////////////////////////////////////////////////////////////////

void free_destinations(void)
{
    Destination *cur = destinations;
    while (cur != NULL) {
        Destination *next = cur->next;
        free(cur);
        cur = next;
    }
    destinations = NULL;
}

void delete_destination(){
    printf("done");
}; 
