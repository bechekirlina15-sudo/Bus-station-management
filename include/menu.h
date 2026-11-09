/*
 * menu.h — The menu shown to the user.
 *
 * Depends on: input.h
 */
#ifndef MENU_H
#define MENU_H

/* Menu option numbers, so main.c reads clearly (no "magic numbers"). */
enum MenuChoice
{
    MENU_ADD = 1,
    MENU_DELETE,
    MENU_MODIFY_TIME,
    MENU_SEARCH_DEST,
    MENU_RESERVE,
    MENU_CANCEL,
    MENU_DISPLAY_ALL,
    MENU_DISPLAY_BY_TIME,
    MENU_STATISTICS,
    MENU_EXIT
};

/* Print the 10 options. */
void menu_show(void);

/* Read the user's choice (1-10) using read_int_range(). */
int menu_get_choice(void);

#endif
