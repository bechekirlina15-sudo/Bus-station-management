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
#include "ui.h"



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

void show_project_info(void) {    printf(
    "Project: Bus station management.\n"
    "Prepared by:\n"
    "          Student1: Zaoui       Nihal       252531494804\n"
    "          Student2: Benzaoui    Asma        252531773119\n"
    "          Student3: BECHEKIR    LINA        252531641009\n"
    "          Student4: Bakhtaoui   Malak       252531214209\n"
    "\n"
    "Groupe number 2\n"
    "Supervised by : Dr.LAACHEMI\n"
    "                                         Academic Year : 2026-2027\n"
    );}



const char *determine_user(void) {
    int choice = 0;

    while (true) {
        ui_box_header("SELECT ROLE", "Choose how you want to enter the system");

        printf("\n");
        ui_option(1, "Client");
        ui_option(2, "Worker");

        choice = read_int_range("Enter your choice: ", 1, 2);

        if (choice == 1) {
            printf(ANSI_GREEN "\n  > You selected Client.\n\n" ANSI_RESET);
            return "client";
        }
        if (choice == 2) {
            printf(ANSI_GREEN "\n  > You selected Worker.\n\n" ANSI_RESET);
            return "worker";
        }

        printf(ANSI_RED "\n  ! Invalid choice. Please enter 1 or 2.\n\n" ANSI_RESET);
    }
}

// A log in function with 3 attempts,
bool login(void) {
    Credentials creds;

    ui_box_header("LOG IN", "Enter your credentials (up to 3 attempts)");

    for (int tries = 0; tries < 3; tries++) {
        printf(ANSI_DIM "\n  Attempt %d of 3\n" ANSI_RESET, tries + 1);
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
            ui_success("Logged in. Welcome back, %s!", current_username);
            return true;
        }
        ui_inline_error("Invalid username or password.");
    }
    ui_error("Too many attempts. Please choose Log in or Sign up again.");
    return false;
}

// this func tries 3 times
bool signup(void) {
    Credentials creds;

    ui_box_header("SIGN UP", "Usernames & passwords cannot be empty or contain ';'");

    for (int tries = 0; tries < 3; tries++) {
        printf(ANSI_DIM "\n  Attempt %d of 3\n" ANSI_RESET, tries + 1);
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
            ui_success("Account created. Welcome, %s!", current_username);
            return true;
        }

        ui_inline_error("Could not create account (username taken or contains ';').");
    }

    ui_error("Too many attempts. Please choose Log in or Sign up again.");
    return false;
}

bool authentication(void) {
    int choice = 0;
    const char *subtitle = (strcmp(user_status, "worker") == 0)
        ? "Worker Portal - Log in or create an account"
        : "Client Portal - Log in or create an account";

    while (true) {
        ui_box_header("AUTHENTICATION", subtitle);

        printf("\n");
        ui_option(1, "Log in");
        ui_option(2, "Sign up");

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

void time_update(void) {
    update_departure();
    update_bus_availability();
}

void show_menu(void) {
    if (strcmp(user_status, "worker") == 0) {
        ui_box_header("WORKER CONTROL PANEL", NULL);

        printf(ANSI_YELLOW ANSI_BOLD "\n  Departures & Schedules\n" ANSI_RESET);
        printf("    " ANSI_CYAN "1" ANSI_RESET "  Add departure         " ANSI_CYAN "2" ANSI_RESET "  Delete departure\n\n");
        printf("    " ANSI_CYAN "3" ANSI_RESET "  Modify time           " ANSI_CYAN "4" ANSI_RESET "  Search departure\n\n");
        printf("    " ANSI_CYAN "5" ANSI_RESET "  Display all           " ANSI_CYAN "6" ANSI_RESET "  Display by time\n\n");

        printf(ANSI_MAGENTA ANSI_BOLD "  Fleet & Destinations\n" ANSI_RESET);
        printf("    " ANSI_CYAN "8" ANSI_RESET "  Add bus               " ANSI_CYAN "9" ANSI_RESET "  Delete bus\n\n");
        printf("    " ANSI_CYAN "10" ANSI_RESET " Add destination       " ANSI_CYAN "11" ANSI_RESET " Delete destination\n\n");
        printf("    " ANSI_CYAN "12" ANSI_RESET " Search bus\n\n");

        printf(ANSI_GREEN ANSI_BOLD "  Bookings, Analytics & Feedback\n" ANSI_RESET);
        printf("    " ANSI_CYAN "7" ANSI_RESET "  Display statistics    " ANSI_CYAN "13" ANSI_RESET " Show all reservations\n\n");
        printf("    " ANSI_CYAN "14" ANSI_RESET " Show feedback\n\n");

        printf(ANSI_DIM "  ──────────────────────────────────────────────────────────\n" ANSI_RESET);
        printf("    " ANSI_RED ANSI_BOLD "0" ANSI_RESET "  Save & Quit\n\n");
    } else {
        ui_box_header("CLIENT MENU", NULL);

        printf(ANSI_YELLOW ANSI_BOLD "\n  Reservations\n" ANSI_RESET);
        printf("    " ANSI_CYAN "1" ANSI_RESET "  Reserve seat          " ANSI_CYAN "3" ANSI_RESET "  Cancel reservation\n\n");
        printf("    " ANSI_CYAN "7" ANSI_RESET "  My reservations\n\n");

        printf(ANSI_MAGENTA ANSI_BOLD "  Schedules & Search\n" ANSI_RESET);
        printf("    " ANSI_CYAN "2" ANSI_RESET "  Search departure      " ANSI_CYAN "4" ANSI_RESET "  Display all\n\n");
        printf("    " ANSI_CYAN "5" ANSI_RESET "  Display by time\n\n");

        printf(ANSI_GREEN ANSI_BOLD "  Feedback\n" ANSI_RESET);
        printf("    " ANSI_CYAN "6" ANSI_RESET "  Add feedback\n\n");

        printf(ANSI_DIM "  ──────────────────────────────────────────────────────────\n" ANSI_RESET);
        printf("    " ANSI_RED ANSI_BOLD "0" ANSI_RESET "  Save & Quit\n\n");
    }
}

int take_user_choice(void) {
    if (strcmp(user_status, "worker") == 0) {
        return read_int_range("Your choice: ", 0, 14);
    }
    return read_int_range("Your choice: ", 0, 7);
}

void do_the_task(int choice) {
    if (strcmp(user_status, "worker") == 0) {
        switch (choice) {
            case 1:  add_departure();                      break;
            case 2:  delete_departure_menu();               break;
            case 3:  modify_time(current_departure);       break;
            case 4:  search_departure(current_departure, 0); break;
            case 5:  display_all();                          break;
            case 6:  display_by_time();                      break;
            case 7:  display_statistics(&current_departure); break;
            case 8:  add_bus();                              break;
            case 9:  delete_bus();                           break;
            case 10: add_destination();                      break;
            case 11: delete_destination();                   break;
            case 12: search_bus();                           break;
            case 13: show_all_reservations();                break;
            case 14: show_feedback();                        break;
        }
    } else {
        switch (choice) {
            case 1:  reserve_seat(current_departure);      break;
            case 2:  search_departure(current_departure, 2); break;
            case 3:  cancel_reservation(current_departure); break;
            case 4:  display_all();                          break;
            case 5:  display_by_time();                      break;
            case 6:  add_feed_back();                        break;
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
    ui_box_header("SAVE & QUIT", "Writing all changes to the files");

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

    // a file that could not be written shows a yellow warning above this box
    ui_success("Saving finished. Goodbye, %s!", current_username);
}
