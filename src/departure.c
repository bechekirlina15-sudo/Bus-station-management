#include "departure.h"
#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Departure *departure_create(
    int departure_number,
    char destination[100],
    Time departure_time,
    Bus assigned_bus,
    int available_seats
) {
    Departure *node = malloc(sizeof(Departure));
    if (node == NULL) {
        return NULL;
    }

    node->departure_number = departure_number;
    strncpy(node->destination, destination, sizeof(node->destination) - 1);
    node->destination[sizeof(node->destination) - 1] = '\0';
    node->departure_time = departure_time;
    node->assigned_bus = assigned_bus;
    node->available_seats = available_seats;
    node->next = NULL;

    return node;
}

void add_departure(
    Departure **head,
    int departure_number,
    char destination[100],
    Time departure_time,
    Bus assigned_bus,
    int available_seats
) {
    if (head == NULL) {
        return;
    }

    Departure *node = departure_create(
        departure_number,
        destination,
        departure_time,
        assigned_bus,
        available_seats
    );
    if (node == NULL) {
        return;
    }

    if (!list_insert(head, node)) {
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
    printf("%-8s %-20s %-8s %-10s %-8s\n",
           "No.", "Destination", "Time", "Bus ID", "Seats");
    printf("------------------------------------------------------------\n");
}

void departure_print(const Departure *d) {
    if (d == NULL) {
        return;
    }
    printf("%-8d %-20s %02d:%02d    %-10s %-8d\n",
           d->departure_number,
           d->destination,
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
        int dep_num;
        char dest[100];
        Time t;
        Bus bus;
        bus.bus_capacity = 0;
        bus.bus_id[0] = '\0';
        int seats;

        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }

        if (sscanf(line, "%d;%99[^;];%d;%d;%19[^;];%d",
                   &dep_num, dest, &t.hours, &t.minutes, bus.bus_id, &seats) == 6) {
            if (t.hours < 0 || t.hours >= 24 || t.minutes < 0 || t.minutes >= 60 || seats < 0) {
                continue;
            }
            Departure *node = departure_create(dep_num, dest, t, bus, seats);
            if (node == NULL) {
                perror("Failed to allocate Departure node");
                break;
            }
            if (!list_insert(head, node)) {
                free(node);
            }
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
        fprintf(file, "%d;%s;%d;%d;%s;%d\n",
                current->departure_number,
                current->destination,
                current->departure_time.hours,
                current->departure_time.minutes,
                current->assigned_bus.bus_id,
                current->available_seats);
        current = current->next;
    }

    fclose(file);
}