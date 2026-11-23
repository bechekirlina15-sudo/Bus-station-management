#include "departure.h"
#include "data.h"
#include "input.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Departure *departure_create(void) {
    Departure *node = malloc(sizeof(Departure));
    if (node == NULL) {
        return NULL;
    }
    while (1)
    {
        node->departure_number = read_int("Departure number: ");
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
        printf("existing departure number. Choose a new unique  one.\n");
    }

    while (1) {
        read_string("Destination: (100<) ", node->destination, sizeof(node->destination));
        if (is_valid_destination(node->destination)) {
            break;
        }
        printf("Unknown destination. Choose a valid destination.\n");
    }

    while (1) {
        char chosen_id[20];
        read_string("Bus ID: (20<) ", chosen_id, sizeof(chosen_id));
        if (find_bus_by_id(chosen_id, &node->assigned_bus)) {
            break;
        }
        printf("Bus not found. Enter a valid Bus ID.\n");
    }

    node->available_seats = node->assigned_bus.bus_capacity;
    node->departure_time = read_time("Departure date & time : ");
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

void delete_departure(Departure **head, int departure_number) {
    if (head == NULL) {
        return;
    }
    list_delete(head, departure_number);
}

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