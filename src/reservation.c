#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reservation.h"
#include "list.h"
#include "input.h"
#include "data.h"
#include "ui.h"
#include <errno.h>





///////////////////////////////////////////////////////////////////////////////////////////////
///  Some static helper funcs
///////////////////////////////////////////////////////////////////////////////////////////////


// creates a new node and fills it, returns NULL if malloc fails
static Reservation *new_reservation(const char *username, int number, int seats)
{
    Reservation *node = malloc(sizeof(Reservation));
    if (node == NULL) {
        ui_log_warning("Out of memory: could not create a reservation.");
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

// prints the current user's reservations in a table numbered 1, 2, 3...
// returns how many it printed (0 = he has none, then nothing is printed)
// used by show_my_reservations() and cancel_reservation()
static int print_my_list(Departure *head)
{
    static const int cols[] = { 3, 9, 16, 16, 5 };

    int count = 0;

    for (Reservation *r = reservations; r != NULL; r = r->next) {
        if (strcmp(r->username, current_username) != 0) {
            continue;                 // not his reservation skip iiiiiiiiiiiit
        }

        if (count == 0) {             // table header printed onl once before the first row
            ui_table_rule(cols, 5, UI_TOP);
            ui_table_cell("#",           cols[0], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("Departure",   cols[1], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("Destination", cols[2], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("Date & Time", cols[3], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("Seats",       cols[4], ANSI_YELLOW ANSI_BOLD);
            ui_table_end_row();
            ui_table_rule(cols, 5, UI_MIDDLE);
        }
        count++;

        char num[16], dep[16], when[TIME_TEXT_MAX], nb_seats[16];
        snprintf(num, sizeof num, "%d", count);
        snprintf(dep, sizeof dep, "%d", r->departure_number);
        snprintf(nb_seats, sizeof nb_seats, "%d", r->seats);

        Departure *d = list_find(head, r->departure_number);
        ui_table_cell(num, cols[0], ANSI_CYAN ANSI_BOLD);
        ui_table_cell(dep, cols[1], ANSI_BOLD);
        if (d != NULL) {
            format_time(d->departure_time, when, sizeof when);
            ui_table_cell(d->destination, cols[2], NULL);
            ui_table_cell(when, cols[3], NULL);
        } else {
            // should not happen if remove_reservations_for_departure() is called on delete
            ui_table_cell("(no longer exists)", cols[2], ANSI_RED);
            ui_table_cell("-", cols[3], ANSI_DIM);
        }
        ui_table_cell(nb_seats, cols[4], ANSI_GREEN);
        ui_table_end_row();
    }

    if (count > 0) {
        ui_table_rule(cols, 5, UI_BOTTOM);
    }
    return count;
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  Files
///////////////////////////////////////////////////////////////////////////////////////////////


// reads every "username;departure_number;seats" line and appends it to the list

// just like load_login_file()
void load_reservation(const char *path)
{
    if (path == NULL) {
        return;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return;   // no file yet = no reservations yet
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        char user[MAX_LOGIN_LEN];
        int number, seats;

        // skips any line that doesn't follow the format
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
        ui_log_warning("Could not write %s (%s).", path, strerror(errno));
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
    ui_box_header("RESERVE A SEAT", "Pick a departure from the list below");

    if (head == NULL) {
        ui_info("There are no departures available for booking.");
        return;
    }

    // show all departures so the client can pick one
    printf("\n");
    print_departure_list(head);
    printf("\n");

    int number = read_int("Enter departure number: ");
    Departure *d = list_find(head, number);
    if (d == NULL) {
        ui_error("Departure %d was not found. No seat was reserved.", number);
        return;
    }
    if (departure_is_full(d)) {
        ui_error("Sorry, departure %d is full. No seat was reserved.", number);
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
            ui_error("Out of memory. No seat was reserved.");
            return;                   // malloc failed, nothing was changed
        }
        append_reservation(r);
    }

    // we take the seats only after the reservation is in the list
    d->available_seats -= seats;

    char when[TIME_TEXT_MAX];
    format_time(d->departure_time, when, sizeof when);
    ui_success("%d seat(s) reserved on departure %d to %s (%s). You now hold %d seat(s) on it.",
               seats, number, d->destination, when, r->seats);
}

// cancel one of the logged-in user's reservations and give the seats back
void cancel_reservation(Departure *head)
{
    ui_box_header("CANCEL RESERVATION", "Choose the reservation to cancel by its #");

    printf("\n");
    int count = print_my_list(head);
    if (count == 0) {
        ui_info("You have no reservations to cancel.");
        return;
    }
    printf("\n");

    int choice = read_int_range("Which one to cancel (0 = go back): ", 0, count);
    if (choice == 0) {
        ui_info("You went back. No reservation was cancelled.");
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
        ui_error("Reservation not found. Nothing was cancelled.");
        return;                       // can't happen, choice is always between 1 and count
    }

    // unlink it from the list
    if (prev == NULL) {
        reservations = cur->next;     // it was the first node
    } else {
        prev->next = cur->next;
    }

    // give the seats back to the departure (if it still exists hhhhhhhh)
    Departure *d = list_find(head, cur->departure_number);
    if (d != NULL) {
        d->available_seats += cur->seats;
    }

    ui_success("Your reservation on departure %d was cancelled. %d seat(s) released.",
               cur->departure_number, cur->seats);
    free(cur);
}

// shows only the logged-in user's reservations
void show_my_reservations(Departure *head)
{
    ui_box_header("MY RESERVATIONS", current_username);

    printf("\n");
    int count = print_my_list(head);
    if (count == 0) {
        ui_info("You have no reservations yet. Use \"Reserve seat\" to book one.");
        return;
    }
    ui_success("You have %d reservation(s).", count);
}




///////////////////////////////////////////////////////////////////////////////////////////////
///  Worker funcs
///////////////////////////////////////////////////////////////////////////////////////////////


// worker view: every reservation of every user
void show_all_reservations(void)
{
    ui_box_header("ALL RESERVATIONS", "Every client and the seats they booked");

    if (reservations == NULL) {
        ui_info("There are no reservations yet.");
        return;
    }

    static const int cols[] = { 16, 9, 16, 5 };
    printf("\n");
    ui_table_rule(cols, 4, UI_TOP);
    ui_table_cell("Username",    cols[0], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Departure",   cols[1], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Destination", cols[2], ANSI_YELLOW ANSI_BOLD);
    ui_table_cell("Seats",       cols[3], ANSI_YELLOW ANSI_BOLD);
    ui_table_end_row();
    ui_table_rule(cols, 4, UI_MIDDLE);

    int count = 0, seats = 0;
    for (Reservation *cur = reservations; cur != NULL; cur = cur->next) {
        char dep[16], nb_seats[16];
        snprintf(dep, sizeof dep, "%d", cur->departure_number);
        snprintf(nb_seats, sizeof nb_seats, "%d", cur->seats);
        Departure *d = list_find(current_departure, cur->departure_number);

        ui_table_cell(cur->username, cols[0], ANSI_BOLD);
        ui_table_cell(dep, cols[1], NULL);
        ui_table_cell(d != NULL ? d->destination : "(unknown)", cols[2], d != NULL ? NULL : ANSI_RED);
        ui_table_cell(nb_seats, cols[3], ANSI_GREEN);
        ui_table_end_row();

        count++;
        seats += cur->seats;
    }
    ui_table_rule(cols, 4, UI_BOTTOM);
    ui_success("%d reservation(s), %d seat(s) in total.", count, seats);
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
        printf(ANSI_DIM "  %d reservation(s) on departure %d were removed.\n" ANSI_RESET,
               removed, number);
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
