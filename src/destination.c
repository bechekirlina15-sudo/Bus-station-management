#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "destination.h"
#include "data.h"
#include "input.h"
#include "ui.h"
#include "list.h"



/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Helper functions for destinations only!
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Case-insensitive compare: true if a and b are the same text ignoring upper/lower case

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

// Returns a ptr to the node with this name while ignoring case or NULL if not found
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

// Appends a node at the end of the list so the file order is kept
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
        ui_log_warning("Could not open %s (%s).", FILE_DESTINATIONS, strerror(errno));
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
        // %63[^;] keeps spaces so "Tizi Ouzou" works
        // cool right?
        if (sscanf(line, "%63[^;];%d", name, &duration) != 2) {
            ui_log_warning("%s line %d: expected 2 fields, line skipped",
                    FILE_DESTINATIONS, line_no);
            continue;
        }

        if (duration < 1) {
            ui_log_warning("%s line %d: invalid distance, line skipped",
                    FILE_DESTINATIONS, line_no);
            continue;
        }

        if (find_destination_node(name) != NULL) {
            ui_log_warning("%s line %d: duplicate destination '%s', line skipped",
                    FILE_DESTINATIONS, line_no, name);
            continue;
        }

        Destination *node = malloc(sizeof(Destination));
        if (node == NULL) {
            ui_log_warning("Out of memory while loading %s.", FILE_DESTINATIONS);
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
        ui_log_warning("Could not write %s (%s).", FILE_DESTINATIONS, strerror(errno));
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
    ui_box_header("ADD DESTINATION", "Add a new city served by the station");
    printf("\n");

    char name[DEST_NAME_MAX];
    read_string("Destination name (max 63 chars, no ';'): ", name, sizeof(name));

    // The ; is the separator in the file so a name can't contain it
    if (strchr(name, ';') != NULL) {
        ui_error("A destination name can't contain ';'. The destination was not added.");
        return;
    }
    if (find_destination_node(name) != NULL) {
        ui_error("Destination %s already exists. The destination was not added.", name);
        return;
    }

    Destination *node = malloc(sizeof(Destination));
    if (node == NULL) {
        ui_error("Out of memory. The destination was not added.");
        return;
    }
    memset(node, 0, sizeof(*node));

    strcpy(node->name, name);
    node->duration = read_int_range("Duration (minutes, 1-10000): ", 1, 10000);
    append_destination(node);

    ui_success("Destination %s was added (trip duration: %d min).", node->name, node->duration);
}


// Returns destination duration/distance value for a destination name or 0 if not found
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


/////////////////////////////////////////////////////////////////////////////////////////////////////////
////  Delete worker option 11
/////////////////////////////////////////////////////////////////////////////////////////////////////

// How many departures of this list go to this destination
static int count_departures_to(Departure *head, const char *name)
{
    int count = 0;
    for (Departure *d = head; d != NULL; d = d->next) {
        if (same_name_ignore_case(d->destination, name)) {
            count++;
        }
    }
    return count;
}

// Table of every destination: Destination | Duration | Upcoming departures
static void print_destination_table(void)
{
    const int cols[] = { 16, 10, 10 };

    ui_table_rule(cols, 3, UI_TOP);
    ui_table_cell("Destination", cols[0], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Duration",    cols[1], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Departures",  cols[2], ANSI_YELLOW ANSI_BOLD);
    ui_table_end_row();
    ui_table_rule(cols, 3, UI_MIDDLE);

    for (Destination *dest = destinations; dest != NULL; dest = dest->next) {
        char duration[16], used[16];
        snprintf(duration, sizeof duration, "%d min", dest->duration);
        snprintf(used, sizeof used, "%d", count_departures_to(current_departure, dest->name));

        ui_table_cell(dest->name, cols[0], ANSI_BOLD);
        ui_table_cell(duration,   cols[1], NULL);
        ui_table_cell(used,       cols[2], NULL);
        ui_table_end_row();
    }
    ui_table_rule(cols, 3, UI_BOTTOM);
}

// W option 11-> delete a destination

void delete_destination(void)
{
    ui_box_header("DELETE DESTINATION", "A destination with upcoming departures can't be deleted");

    if (destinations == NULL) {
        ui_info("There are no destinations in the system.");
        return;
    }

    printf("\n");
    print_destination_table();
    printf("\n");

    char name[DEST_NAME_MAX];
    read_string("Destination to delete: ", name, sizeof(name));

    Destination *dest = find_destination_node(name);   // ignores upper/lower case
    if (dest == NULL) {
        ui_error("Destination %s was not found. Nothing was deleted.", name);
        return;
    }

    // used by upcoming departures   sorry can't delete
    int upcoming = count_departures_to(current_departure, dest->name);
    if (upcoming > 0) {
        printf(ANSI_MAGENTA ANSI_BOLD "\n  Upcoming departures to %s\n" ANSI_RESET, dest->name);
        departure_print_header();
        for (Departure *d = current_departure; d != NULL; d = d->next) {
            if (same_name_ignore_case(d->destination, dest->name)) {
                departure_print(d);
            }
        }
        departure_print_footer();
        ui_error("%s has %d upcoming departure(s). Delete those departures first. "
                 "The destination was not deleted.", dest->name, upcoming);
        return;
    }


    int past = count_departures_to(past_departure, dest->name);
    if (past > 0) {
        printf(ANSI_YELLOW "\n  ! %d past departure(s) went to %s. They will be removed\n"
               "    from the history too.\n" ANSI_RESET, past, dest->name);
    }
    printf("\n");
    if (read_int_range("Delete this destination? (1 = yes, 0 = no): ", 0, 1) == 0) {
        ui_info("You went back. %s was not deleted.", dest->name);
        return;
    }

    Departure *d = past_departure;
    while (d != NULL) {
        Departure *next = d->next;
        if (same_name_ignore_case(d->destination, dest->name)) {
            list_delete(&past_departure, d->departure_number);
        }
        d = next;
    }

    // 4) Unlink the destination from the list and free it
    char deleted_name[DEST_NAME_MAX];
    strcpy(deleted_name, dest->name);             // keep the name for the message

    if (destinations == dest) {
        destinations = dest->next;                // it was the first node
    } else {
        Destination *prev = destinations;
        while (prev->next != dest) {
            prev = prev->next;
        }
        prev->next = dest->next;
    }
    free(dest);

    if (past > 0) {
        ui_success("Destination %s was deleted, with %d past departure(s) from the history.",
                   deleted_name, past);
    } else {
        ui_success("Destination %s was deleted.", deleted_name);
    }
}
