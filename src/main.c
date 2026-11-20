#include <stdio.h>
#include <string.h>
#include "data.h"
#include "resevation.h"
#include "departure.h"
#include "list.h"
#include "station.h"
#include "helper.h"


int main(void) {
    show_project_info();

    strcpy(user_status, determine_user()); // sets the global variable
    load_files();
    authentication();  //sign in or login

    int choice;
    do {
        show_menu();
        choice = take_user_choice();
        do_the_task(choice);
    } while (choice != 0);

    return 0;
}