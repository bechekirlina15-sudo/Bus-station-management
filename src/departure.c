#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



#include "departure.h"
#include "data.h"
#include "input.h"
#include "list.h"
#include "bus.h"
#include "destination.h"


/////////////////////////////////////////////////////////////////////////////////////////////////////
///  Helper functions for departure only!
///////////////////////////////////////////////////////////////////////////////////////////////////////


// true if another departure in the list already uses this bus at this exact time
static bool bus_busy_at(const char *bus_id, Time when) {
    Departure *curr = current_departure;
    while (curr != NULL) {
        if (strcmp(curr->assigned_bus.bus_id, bus_id) == 0 &&
            time_compare(curr->departure_time, when) == 0) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

// Remove (and free) every reservation made for this departure number
static void remove_reservations_for_departure(int number) {
    Reservation *prev = NULL;
    Reservation *curr = reservations;
    while (curr != NULL) {
        Reservation *next = curr->next;
        if (curr->departure_number == number) {
            if (prev == NULL) {
                reservations = next;
            } else {
                prev->next = next;
            }
            free(curr);
        } else {
            prev = curr;
        }
        curr = next;
    }
}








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

    // 1/ make sure departure number is in a range and unique
    while (1) {

        node->departure_number = read_int_range("Departure number: ", 1, 99999);
        bool duplicate = false;
        Departure *curr = current_departure;


        while (curr != NULL) {
            if (curr->departure_number == node->departure_number) {
                duplicate = true;
                break;
            }
            curr = curr->next;
        }


        if (!duplicate) {
            break;
        }
        printf("Existing departure number. Choose a new unique one.\n");
    }

    // 2/ read destination
    while (1) {
        read_string("Destination: (100<) ", node->destination, sizeof(node->destination));
        if (is_valid_destination(node->destination)) {
            break;
        }
        printf("Unknown destination. Choose a valid destination.\n");
    }

    // 3/Time BEFORE the bus, so we can check whether the bus is free at that time
    node->departure_time = read_time("Departure date & time : ");

    // 4/ the bus: must exist, be available, and not be used at the same time
    while (1) {
        char chosen_id[20];
        read_string("Bus ID: (20<) ", chosen_id, sizeof(chosen_id));

        if (!find_bus_by_id(chosen_id, &node->assigned_bus)) {
            printf("Bus not found. Enter a valid Bus ID.\n");
            continue;
        }
        if (node->assigned_bus.bus_availability == 0) {
            printf("Bus %s is not available. Choose another bus.\n", chosen_id);
            continue;
        }
        if (bus_busy_at(chosen_id, node->departure_time)) {
            printf("Bus %s already has a departure at that time. Choose another bus.\n",
                   chosen_id);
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
        return;
    }

    if (!list_insert(&current_departure, node)) {
        free(node);
    }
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

// Worker menu option 2: asks, deletes, prints the result
void delete_departure_menu(void) {
    int number = read_int_range("Departure number to delete: ", 1, 99999);

    if (delete_departure(&current_departure, number)) {
        printf("Departure %d deleted.\n", number);
    } else {
        printf("Departure %d not found.\n", number);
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


// function gets get time in seconds
// then loads it to our time struct
// then checks are current departure list
// and move to past departures , the departures that have allready leaft :0
void update_departure(void) {
    time_t raw = time(NULL);
    struct tm *lt = localtime(&raw);
    if (lt == NULL) {
        return;
    }

    Time now = {0};
    now.year    = lt->tm_year + 1900;
    now.month   = lt->tm_mon + 1;
    now.day     = lt->tm_mday;
    now.hours   = lt->tm_hour;
    now.minutes = lt->tm_min;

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

void departure_print_header(void) {
    printf("%-8s %-20s %-16s %-10s %-8s\n",
           "No.", "Destination", "Date & Time", "Bus ID", "Seats");
    printf("--------------------------------------------------------------------\n");
}

void departure_print(const Departure *d) {
    if (d == NULL) {
        return;
    }
    printf("%-8d %-20s %04d-%02d-%02d %02d:%02d %-10s %-8d\n",
           d->departure_number,
           d->destination,
           d->departure_time.year,
           d->departure_time.month,
           d->departure_time.day,
           d->departure_time.hours,
           d->departure_time.minutes,
           d->assigned_bus.bus_id,
           d->available_seats);
}

void print_departure_list(Departure *head) {
    departure_print_header();
    Departure *current = head;
    while (current != NULL) {
        departure_print(current);
        current = current->next;
    }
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
    print_departure_list(current_departure);
}


void display_by_time(void) {
    print_ordered_departure_list(&current_departure);
}


///////////////////////////////////////////////////////////////////////////////////////////////////
////       Handeling departure files
///////////////////////////////////////////////////////////////////////////////////////////////


// Departure load
void Load_departures(const char *path, Departure **head) {
    if (path == NULL || head == NULL) {
        return;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror(path);   /* e.g. "files/current_departures.txt: No such file or directory" */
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
            perror("Failed to allocate Departure node");
            break;
        }
        memset(node, 0, sizeof(*node));

        char bus_id[20] = "";
        if (sscanf(line, "%d;%99[^;];%d;%d;%d;%d;%d;%19[^;];%d",
                   &node->departure_number,
                   node->destination,
                   &node->departure_time.year,
                   &node->departure_time.month,
                   &node->departure_time.day,
                   &node->departure_time.hours,
                   &node->departure_time.minutes,
                   bus_id,
                   &node->available_seats) != 9) {
            fprintf(stderr, "%s line %d: expected 9 fields, line skipped\n", path, line_no);
            free(node);
            continue;
        }

        /* date / time / seats in range */
        if (node->departure_number < 1 ||
            node->departure_time.month < 1 || node->departure_time.month > 12 ||
            node->departure_time.day < 1 || node->departure_time.day > 31 ||
            node->departure_time.hours < 0 || node->departure_time.hours >= 24 ||
            node->departure_time.minutes < 0 || node->departure_time.minutes >= 60 ||
            node->available_seats < 0) {
            fprintf(stderr, "%s line %d: invalid number/date/time/seats, line skipped\n",
                    path, line_no);
            free(node);
            continue;
        }

        /* destination must exist */
        if (!is_valid_destination(node->destination)) {
            fprintf(stderr, "%s line %d: unknown destination '%s', line skipped\n",
                    path, line_no, node->destination);
            free(node);
            continue;
        }

        /* bus must exist; this also fills bus_capacity, bus_availability, ... */
        if (!find_bus_by_id(bus_id, &node->assigned_bus)) {
            fprintf(stderr, "%s line %d: unknown bus '%s', line skipped\n",
                    path, line_no, bus_id);
            free(node);
            continue;
        }

        /* can't have more free seats than the bus has seats */
        if (node->available_seats > node->assigned_bus.bus_capacity) {
            fprintf(stderr, "%s line %d: %d seats but bus %s has only %d, line skipped\n",
                    path, line_no, node->available_seats, bus_id,
                    node->assigned_bus.bus_capacity);
            free(node);
            continue;
        }

        node->next = NULL;
        if (!list_insert(head, node)) {
            fprintf(stderr, "%s line %d: duplicate departure %d, line skipped\n",
                    path, line_no, node->departure_number);
            free(node);
        }
    }

    fclose(file);
}


/*  Old load departure
void Load_departures(const char *path, Departure **head) {
    if (path == NULL || head == NULL) {
        return;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        Departure *node = malloc(sizeof(Departure));
        if (node == NULL) {
            perror("Failed to allocate Departure node");
            break;
        }
        memset(node, 0, sizeof(*node));

        if (sscanf(line, "%d;%99[^;];%d;%d;%d;%d;%d;%19[^;];%d",
                   &node->departure_number,
                   node->destination,
                   &node->departure_time.year,
                   &node->departure_time.month,
                   &node->departure_time.day,
                   &node->departure_time.hours,
                   &node->departure_time.minutes,
                   node->assigned_bus.bus_id,
                   &node->available_seats) == 9) {
            if (node->departure_time.month < 1 || node->departure_time.month > 12 ||
                node->departure_time.day < 1 || node->departure_time.day > 31 ||
                node->departure_time.hours < 0 || node->departure_time.hours >= 24 ||
                node->departure_time.minutes < 0 || node->departure_time.minutes >= 60 ||
                node->available_seats < 0) {
                free(node);
                continue;
            }
            if (!list_insert(head, node)) {
                free(node);
            }
        } else {
            free(node);
        }
    }

    fclose(file);
}

*/

void save_departures(const char *path, Departure *head) {
    if (path == NULL) {
        return;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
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
