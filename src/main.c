#include <stdio.h>
#include <string.h>
#include "data.h"
#include "reservation.h"
#include "departure.h"
#include "list.h"
#include "station.h"
#include "helper.h"
#include "ui.h"


int main(void) {
    show_project_info();

    strcpy(user_status, determine_user()); // sets the global variable

    load_files();
    time_update();

    authentication();  //sign in or login

    int choice;
    show_menu();
    while ((choice = take_user_choice()) != 0) {
        do_the_task(choice);

        if (ui_next_action() == 0) {
            break;                      // 0 -> save & quit
        }
        show_menu();                    // 1 -> show the menu again
    }

    save_and_quit();
    free_all_lists();

    return 0;
}
