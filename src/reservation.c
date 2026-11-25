#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reservation.h"
#include "list.h"
#include "input.h"

// the user who is logged in, it's filled by login() / signup() in helper.c
// [] without a size so it matches however it's declared there
extern char current_username[];

// empty list at the start, it holds the reservations of ALL users
// static = only reservation.c can touch it, other files go through the funcs below
static Reservation *reservations = NULL;




///////////////////////////////////////////////////////////////////////////////////////////////
///  Some static helper funcs
///////////////////////////////////////////////////////////////////////////////////////////////


// creates a new node and fills it, returns NULL if malloc fails
static Reservation *new_reservation(const char *username, int number, int seats)
{
    Reservation *node = malloc(sizeof(Reservation));
    if (node == NULL) {
        perror("Failed to allocate reservation node");
        return NULL;
    }
    strncpy(node->username, username, MAX_LOGIN_LEN - 1);
    node->username[MAX_LOGIN_LEN - 1] = '\0';
    node->departure_number = number;
    node->seats = seats;
    node->next = NULL;
    return node;
}

// adds a node at the end of the list, so the list keeps the same order as the file
static void append_reservation(Reservation *node)
{
    node->next = NULL;

    if (reservations == NULL) {
        reservations = node;          // list was empty
        return;
    }

    Reservation *tail = reservations;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node;
}

// returns the reservation of this user on this departure, or NULL if he has none
static Reservation *find_reservation(const char *username, int number)
{
    for (Reservation *cur = reservations; cur != NULL; cur = cur->next) {
        if (cur->departure_number == number && strcmp(cur->username, username) == 0) {
            return cur;
        }
    }
    return NULL;
}

// prints the current user's reservations numbered 1, 2, 3...
// returns how many it printed (0 = he has none)
// used by show_my_reservations() and cancel_reservation()
static int print_my_list(Departure *head)
{
    int count = 0;

    for (Reservation *r = reservations; r != NULL; r = r->next) {
        if (strcmp(r->username, current_username) != 0) {
            continue;                 // not his reservation, skip it
        }
        count++;

        Departure *d = list_find(head, r->departure_number);
        if (d != NULL) {
            printf("  %d. Departure %d to %-20s %02d/%02d/%d %02d:%02d   %d seat(s)\n",
                   count, r->departure_number, d->destination,
                   d->departure_time.day, d->departure_time.month, d->departure_time.year,
                   d->departure_time.hours, d->departure_time.minutes,
                   r->seats);
        } else {
            // should not happen if remove_reservations_for_departure() is called on delete
            printf("  %d. Departure %d (no longer exists)   %d seat(s)\n",
                   count, r->departure_number, r->seats);
        }
    }
    return count;
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  Files
///////////////////////////////////////////////////////////////////////////////////////////////


// reads every "username;departure_number;seats" line and appends it to the list
// same idea as load_login_file() in login.c
void load_reservation(const char *path)
{
    if (path == NULL) {
        return;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return;   // no file yet = no reservations yet, that's normal the first time
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        char user[MAX_LOGIN_LEN];
        int number, seats;

        // skips any line that doesn't follow the format (empty line, broken line...)
        if (sscanf(line, "%63[^;\r\n];%d;%d", user, &number, &seats) != 3 || seats <= 0) {
            continue;
        }

        Reservation *node = new_reservation(user, number, seats);
        if (node == NULL) {
            break;
        }
        append_reservation(node);
    }

    fclose(file);
}

// writes every node as "username;departure_number;seats"
// it does NOT free the list, free_reservations() does that at quit
void save_reservation(const char *path)
{
    if (path == NULL) {
        return;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        perror("Could not open reservation file for writing");
        return;
    }

    for (Reservation *cur = reservations; cur != NULL; cur = cur->next) {
        fprintf(file, "%s;%d;%d\n", cur->username, cur->departure_number, cur->seats);
    }

    fclose(file);
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  Client funcs
///////////////////////////////////////////////////////////////////////////////////////////////


// reserve seats on a departure for the logged-in user
void reserve_seat(Departure *head)
{
    if (head == NULL) {
        printf("No departures.\n");
        return;
    }

    // show all departures so the client can pick one
    printf("Departures:\n");
    departure_print_header();
    for (Departure *cur = head; cur != NULL; cur = cur->next) {
        departure_print(cur);
    }

    int number = read_int("Enter departure number: ");
    Departure *d = list_find(head, number);
    if (d == NULL) {
        printf("Departure %d not found.\n", number);
        return;
    }
    if (departure_is_full(d)) {
        printf("Sorry, departure %d is full.\n", number);
        return;
    }

    // he can't take more seats than what's left
    char prompt[64];
    snprintf(prompt, sizeof prompt, "How many seats (1-%d)? ", d->available_seats);
    int seats = read_int_range(prompt, 1, d->available_seats);

    // if he already has a reservation on this departure we add to it, no second line
    Reservation *r = find_reservation(current_username, number);
    if (r != NULL) {
        r->seats += seats;
    } else {
        r = new_reservation(current_username, number, seats);
        if (r == NULL) {
            return;                   // malloc failed, nothing was changed
        }
        append_reservation(r);
    }

    // we take the seats only after the reservation is in the list
    d->available_seats -= seats;

    printf("Reserved %d seat(s) on departure %d. You now have %d seat(s) on it.\n",
           seats, number, r->seats);
}

// cancel one of the logged-in user's reservations and give the seats back
void cancel_reservation(Departure *head)
{
    printf("Your reservations:\n");
    int count = print_my_list(head);
    if (count == 0) {
        printf("You have no reservations.\n");
        return;
    }

    int choice = read_int_range("Which one to cancel (0 = go back): ", 0, count);
    if (choice == 0) {
        return;
    }

    // walk the list again and stop at his reservation number "choice"
    // prev is kept so we can unlink the node
    Reservation *prev = NULL;
    Reservation *cur = reservations;
    int i = 0;
    while (cur != NULL) {
        if (strcmp(cur->username, current_username) == 0) {
            i++;
            if (i == choice) {
                break;
            }
        }
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        return;                       // can't happen, choice is always between 1 and count
    }

    // unlink it from the list
    if (prev == NULL) {
        reservations = cur->next;     // it was the first node
    } else {
        prev->next = cur->next;
    }

    // give the seats back to the departure (if it still exists)
    Departure *d = list_find(head, cur->departure_number);
    if (d != NULL) {
        d->available_seats += cur->seats;
    }

    printf("Reservation on departure %d cancelled, %d seat(s) given back.\n",
           cur->departure_number, cur->seats);
    free(cur);
}

// shows only the logged-in user's reservations
void show_my_reservations(Departure *head)
{
    printf("Your reservations:\n");
    if (print_my_list(head) == 0) {
        printf("You have no reservations.\n");
    }
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  Worker funcs
///////////////////////////////////////////////////////////////////////////////////////////////


// worker view: every reservation of every user
void show_all_reservations(void)
{
    if (reservations == NULL) {
        printf("No reservations.\n");
        return;
    }

    printf("%-20s %-10s %s\n", "Username", "Departure", "Seats");

    int count = 0, seats = 0;
    for (Reservation *cur = reservations; cur != NULL; cur = cur->next) {
        printf("%-20s %-10d %d\n", cur->username, cur->departure_number, cur->seats);
        count++;
        seats += cur->seats;
    }
    printf("%d reservation(s), %d seat(s) in total.\n", count, seats);
}

// deletes every reservation on this departure
// call it when a worker deletes a departure, so no reservation points to nothing
void remove_reservations_for_departure(int number)
{
    Reservation *prev = NULL;
    Reservation *cur = reservations;
    int removed = 0;

    while (cur != NULL) {
        Reservation *next = cur->next;   // saved before free(cur)

        if (cur->departure_number == number) {
            if (prev == NULL) {
                reservations = next;      // it was the first node
            } else {
                prev->next = next;
            }
            free(cur);
            removed++;
            // prev stays the same because cur is gone
        } else {
            prev = cur;
        }
        cur = next;
    }

    if (removed > 0) {
        printf("%d reservation(s) on departure %d were removed.\n", removed, number);
    }
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  At quit
///////////////////////////////////////////////////////////////////////////////////////////////


// frees every node and sets the list back to NULL
// call it at quit, AFTER save_reservation()
void free_reservations(void)
{
    Reservation *cur = reservations;
    while (cur != NULL) {
        Reservation *next = cur->next;
        free(cur);
        cur = next;
    }
    reservations = NULL;
}
 