/* include/helper.h */
#ifndef HELPER_H
#define HELPER_H

#include <stdbool.h>

void show_project_info(void);
const char *determine_user(void);
bool login(void);

void show_menu(const char *user_status);
int take_user_choice(const char *user_status);
void do_the_task(const char *user_status, int choice);

void load_files(const char *user_status);
void save_and_quit(void);

#endif