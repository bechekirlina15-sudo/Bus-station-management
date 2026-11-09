/*
 * main.c — Program entry point. Only the main loop lives here.
 *
 * The list head is owned by main and passed to the features.
 *
 * Depends on: menu.h, station.h, list.h
 */
#include <stdio.h>

#include "departure.h"
#include "list.h"
#include "station.h"
#include "menu.h"

int main(void)
{
    Departure *head = NULL;   // empty list at start
    int choice;

    do
    {
        menu_show();
        choice = menu_get_choice();

        switch (choice)
        {
            case MENU_ADD:             op_add_departure(&head);      break;
            case MENU_DELETE:          op_delete_departure(&head);   break;
            case MENU_MODIFY_TIME:     op_modify_time(head);         break;
            case MENU_SEARCH_DEST:     op_search_destination(head);  break;
            case MENU_RESERVE:         op_reserve_seat(head);        break;
            case MENU_CANCEL:          op_cancel_reservation(head);  break;
            case MENU_DISPLAY_ALL:     op_display_all(head);         break;
            case MENU_DISPLAY_BY_TIME: op_display_by_time(&head);    break;
            case MENU_STATISTICS:      op_display_statistics(head);  break;
            case MENU_EXIT:            break;
        }
    }
    while (choice != MENU_EXIT);

    list_free(&head);         // feature 10: free memory before exiting
    printf("Goodbye!\n");
    return 0;
}
