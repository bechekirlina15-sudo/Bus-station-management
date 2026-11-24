#ifndef HELPER_H
#define HELPER_H

#include <stdbool.h>

void show_project_info(void);
const char *determine_user(void);

bool login(void);
bool signup(void);
bool authentication(void);

void show_menu(void);
int  take_user_choice(void);
void do_the_task(int choice);

void load_files(void);
void save_and_quit(void);
void time_update(void);

#endif