#include <stdio.h>
#include <string.h>
#include <stdbool.h>



#include "data.h"
#include "departure.h"
#include "login.h"
#include "list.h"
#include "station.h"
#include "helper.h"
#include "input.h"
#include "bus.h"
#include "destination.h"
#include "reservation.h"
#include "feedback.h"


char worker_menu[] =
    "0  - Quit\n"
    "1  - Add departure\n"
    "2  - Delete departure\n"
    "3  - Modify time\n"
    "4  - Search departure\n"
    "5  - Display all\n"
    "6  - Display by time\n"
    "7  - Display statistics\n"
    "8  - Add bus\n"
    "9  - Add destination\n"
    "10 - Search bus\n"
    "11 - Show all reservations\n"
    "12 - Show feedback\n";


char client_menu[] =
    "0 - Quit\n"
    "1 - Reserve seat\n"
    "2 - Search departure\n"
    "3 - Cancel reservation\n"
    "4 - Display all\n"
    "5 - Display by time\n"
    "6 - Add feedback\n"
    "7 - My reservations\n";



char project_info[256] = "";

void show_project_info(void) {}

const char *determine_user(void) {
    int choice = 0;

    while (true) {
        printf("1. client\n");
        printf("2. Worker\n");

        choice = read_int_range("Enter your choice: ", 1, 2);

        if (choice == 1) {
            printf("You selected Client.\n");
            return "client";
        }
        if (choice == 2) {
            printf("You selected Worker.\n");
            return "worker";
        }

        printf("Invalid choice. Please enter 1 or 2.\n");
    }
}

// A log in function with 3 attempts,

bool login(void) {
    Credentials creds;

    for (int tries = 0; tries < 3; tries++) {
        read_string("Username: ", creds.username, sizeof creds.username);
        read_string("Password: ", creds.password, sizeof creds.password);



        bool ok;
        if (strcmp(user_status, "worker") == 0) {
            ok = check_worker_login(&creds);
        } else {
            ok = check_client_login(&creds);
        }

        if (ok) {
            strcpy(current_username, creds.username);
            return true;
        }
        printf("Invalid username or password.\n");
    }
    printf("Too many attempts.\n");
    return false;
}


//this func tries 3 times


bool signup(void) {
    Credentials creds;

    for (int tries = 0; tries < 3; tries++) {
        read_string("Choose a username: ", creds.username, sizeof creds.username);
        read_string("Choose a password: ", creds.password, sizeof creds.password);

        bool registered;
        if (strcmp(user_status, "worker") == 0) {
            registered = register_worker(&creds);
        } else {
            registered = register_client(&creds);
        }

        if (registered) {
            strcpy(current_username, creds.username);
            printf("Account created. Welcome, %s!\n", current_username);
            return true;
        }

        printf("Could not create account (username taken or contains ';').\n");
    }

    printf("Too many attempts.\n");
    return false;
}


bool authentication(void) {
    int choice = 0;

    while (true) {
        printf("1. Log in\n");
        printf("2. Sign up\n");

        choice = read_int_range("Enter your choice: ", 1, 2);

        if (choice == 1) {
            if (login()) {
                return true;
            }
        } else if (choice == 2) {
            if (signup()) {
                return true;
            }
        }
    }
}


void time_update(void) {    //not done yet
    update_bus_availability();
    update_departure();
}

void show_menu(void) {
    if (strcmp(user_status, "worker") == 0) {
        printf("%s", worker_menu);
    } else {
        printf("%s", client_menu);
    }
}


int take_user_choice(void) {
    if (strcmp(user_status, "worker") == 0) {
        return read_int_range("Your choice: ", 0, 12);
    }
    return read_int_range("Your choice: ", 0, 7);
}

void do_the_task(int choice) {

    if (strcmp(user_status, "worker") == 0) {
        switch (choice) {
            case 0:  save_and_quit();                       break;
            case 1:  add_departure();                       break;
            case 2: delete_departure_menu();                break;
            case 3:  modify_time(current_departure);        break;

            // function will ask worker for the filter of search
            // either by ID or destination
            case 4:  search_departure(current_departure, 0);  break;
            case 5:  display_all();                           break;
            case 6:  display_by_time();                       break;
            case 7:  display_statistics(&current_departure);  break;
            case 8:  add_bus();                               break;
            case 9:  add_destination();                       break;
            case 10: search_bus();                            break;
            case 11: show_all_reservations();                 break;
            case 12: show_feedback();                         break;
        }
    } else {
        switch (choice) {
            case 0:  save_and_quit();      break;
            case 1:  reserve_seat(current_departure);       break;

            // we are limiting the user to the destination filter only
            case 2:  search_departure(current_departure, 2);   break;
            case 3:  cancel_reservation(current_departure); break;
            case 4:  display_all();        break;
            case 5:  display_by_time();    break;
            case 6:  add_feed_back();      break;
            case 7:  show_my_reservations(current_departure); break;
        }
    }

}

// ALL FILES
void load_files(void) {
    load_buses();
    load_destination();
    load_departures(FILE_CURRENT_DEPARTURES, &current_departure);
    load_departures(FILE_OLD_DEPARTURES, &past_departure);
    load_reservation(FILE_RESERVATIONS);                       // for everyone now

    if (strcmp(user_status, "worker") == 0) {
        load_worker_logins(&worker_logins, FILE_PASS_WORKER);
    } else {
        load_user_logins(&client_logins, FILE_PASS_CLIENT);
    }
}

void save_and_quit(void) {
    save_departures(FILE_CURRENT_DEPARTURES, current_departure);
    save_departures(FILE_OLD_DEPARTURES, past_departure);
    save_buses();
    save_destination();
    save_reservation(FILE_RESERVATIONS);

    if (strcmp(user_status, "worker") == 0) {
        save_worker_logins(&worker_logins, FILE_PASS_WORKER);
    } else {
        save_user_logins(&client_logins, FILE_PASS_CLIENT);
    }
}
