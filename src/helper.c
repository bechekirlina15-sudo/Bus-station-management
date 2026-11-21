#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "data.h"
#include "departure.h"
#include "login.h"
#include "list.h"
#include "station.h"

char worker_menu[256] = "0-quit\n...";
char client_menu[256] = "0-quit\n...";

void show_project_info(void) {}

char *determine_user(void) {
    int choice = 0;

    while (true) {
        printf("1. client\n");
        printf("2. Worker\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("You selected Customer.\n");
            return "client";
        }
        if (choice == 2) {
            printf("You selected Worker.\n");
            return "worker";
        }

        printf("Invalid choice. Please enter 1 or 2.\n");
    }
}

bool login(void) {
    Credentials creds;

    while (true) {
        printf("Username: ");
        scanf("%63s", creds.username);

        printf("Password: ");
        scanf("%63s", creds.password);

        bool authenticated = false;
        if (strcmp(user_status, "worker") == 0) {
            authenticated = check_worker_login(&creds);
        } else {
            authenticated = check_client_login(&creds);
        }

        if (authenticated) {
            strcpy(current_username, creds.username);
            return true;
        }

        printf("Invalid username or password. Try again.\n");
    }
}


bool signup(void) {
    Credentials creds;

    while (true) {
        printf("Choose a username: ");
        scanf("%63s", creds.username);

        printf("Choose a password: ");
        scanf("%63s", creds.password);

        bool registered = false;
        if (strcmp(user_status, "worker") == 0) {
            registered = register_worker(&creds);   //use user status in your funtion, its a global var
        } else {
            registered = register_client(&creds);
        }

        if (registered) {
            strcpy(current_username, creds.username);
            return true;
        }

        printf("Could not create account. Try another username.\n");
    }
}


bool authentication(void) {
    int choice = 0;

    while (true) {
        printf("1. Log in\n");
        printf("2. Sign up\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (login()) {
                return true;
            }
        } else if (choice == 2) {
            if (signup()) {
                return true;
            }
        } else {
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }
}


void show_menu(const char *user_status) {
  if (strcmp(user_status, "worker") == 0) {
    printf("%s", worker_menu);
  } else {
    printf("%s", client_menu);
  }
}

int take_user_choice(const char *user_status) {
  // show menu for each client or worker
  int choice = 0;

  if (strcmp(user_status, "worker") == 0) {
    switch (choice) {
      case 0: save_and_quit(); break;
      case 1: add_departure(&current_departure, 0, "", (Time){0, 0}, (Bus){"", 0}, 0); break;
      case 2: delete_departure(&current_departure, 0); break;
      case 3: modify_time(current_departure); break;
      case 4: search_destination(current_departure); break; // add the func add bus, add destination
      case 5: display_all(current_departure); break;
      case 6: display_by_time(&current_departure); break;
      case 7: display_statistics(current_departure); break;
      case 8: break;
    }
  } else {
    switch (choice) {
      case 0: save_and_quit(); break;
      case 1: reserve_seat(current_departure); break;
      case 2: search_departure(current_departure); break;
      case 3: cancel_reservation(current_departure); break; // real money
      case 4: display_all(current_departure); break;
      case 5: display_by_time(&current_departure); break;
      case 6: add_feed_back(); break;
    }
  }

  return choice;
}

// ALL FILES
void load_files(const char *user_status) {
  Load_departures(FILE_CURRENT_DEPARTURES, &current_departure);
  Load_departures(FILE_OLD_DEPARTURES, &past_departure);
  load_buses();
  load_destination();

  if (strcmp(user_status, "worker") == 0) {
    load_worker_logins(&worker_logins, FILE_PASS_WORKER);
  } else {
    load_reservation();
    load_user_logins(&client_logins, FILE_PASS_CLIENT);
  }
}

void save_and_quit(void) {
  save_departures(FILE_CURRENT_DEPARTURES, current_departure);
  save_departures(FILE_OLD_DEPARTURES, past_departure);
  save_buses();
  save_destination();
  save_reservation();

  if (strcmp(user_status, "worker") == 0) {
    save_worker_logins(&worker_logins, FILE_PASS_WORKER);
  } else {
      save_user_logins(&client_logins, FILE_PASS_CLIENT);
  }
}
