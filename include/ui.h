#ifndef UI_H
#define UI_H

/*
 * ui.h - everything that makes the program output look the same everywhere.
 * Same colors and the same box style as the main menu.
 *
 * Every operation ends with ONE result box:
 *     ui_success(...)  green  -> the operation worked
 *     ui_error(...)    red    -> the operation failed / nothing was changed
 *     ui_info(...)     yellow -> nothing to do (empty list, user went back...)
 */

#include <stdbool.h>

// Colors (moved here from helper.c so every file can use them)
#define ANSI_RESET   "\033[0m"
#define ANSI_BOLD    "\033[1m"
#define ANSI_DIM     "\033[2m"
#define ANSI_CYAN    "\033[36m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_GREEN   "\033[32m"
#define ANSI_RED     "\033[31m"
#define ANSI_MAGENTA "\033[35m"

// Inside width of every box (same as the menu box)
#define UI_WIDTH 58

// Title box used at the top of every screen (was print_box_header in helper.c)
void ui_box_header(const char *title, const char *subtitle);

// Build your own box: open, add lines (printf style, colors allowed), close
void ui_box_open(const char *color);
void ui_box_line(const char *color, const char *fmt, ...);
void ui_box_close(const char *color);

// Result boxes, printf style:  ui_success("Departure %d added.", n);
void ui_success(const char *fmt, ...);
void ui_error(const char *fmt, ...);
void ui_info(const char *fmt, ...);

// One red line under a prompt, when the user must type again ("  ! ...")
void ui_inline_error(const char *fmt, ...);

// One yellow line on stderr, for problems found while loading/saving files
void ui_log_warning(const char *fmt, ...);

// A numbered option line like the menu: "    1  Departure ID"
void ui_option(int number, const char *label);

// Tables: widths[] = width of the text in each column
#define UI_TOP    0
#define UI_MIDDLE 1
#define UI_BOTTOM 2
void ui_table_rule(const int *widths, int columns, int position);
void ui_table_cell(const char *text, int width, const char *color);   // color can be NULL
void ui_table_end_row(void);

// A bar like [##########----------] for percentages (0..100)
void ui_progress_bar(char *out, int out_size, double percent, int length);

// Asked after every operation instead of printing the menu again.
// Returns 1 = show the menu, 0 = save & quit
int ui_next_action(void);

#endif
