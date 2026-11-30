#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "ui.h"
#include "input.h"   // read_int_range


/////////////////////////////////////////////////////////////////////////////////////////////////
///  Static helpers
/////////////////////////////////////////////////////////////////////////////////////////////////

// Prints a horizontal line made of n times the piece "─"
static void repeat(const char *piece, int n)
{
    for (int i = 0; i < n; i++) {
        fputs(piece, stdout);
    }
}

// How many columns a text takes on screen:
// colors (\033[...m) take 0 columns and a UTF-8 letter like "─" or "é" takes 1
static int visible_len(const char *s)
{
    int len = 0;
    while (*s != '\0') {
        if (*s == '\033') {                       // skip the whole color code
            while (*s != '\0' && *s != 'm') {
                s++;
            }
            if (*s == 'm') {
                s++;
            }
            continue;
        }
        if (((unsigned char)*s & 0xC0) != 0x80) { // not a UTF-8 continuation byte
            len++;
        }
        s++;
    }
    return len;
}

// Prints text and then enough spaces so it takes exactly `width` columns.
// If the text is too long it is cut and ends with "…"  (text must not contain colors)
static void print_fit(const char *text, int width)
{
    int len = visible_len(text);
    if (len <= width) {
        fputs(text, stdout);
        repeat(" ", width - len);
        return;
    }

    int shown = 0;
    const char *p = text;
    while (*p != '\0') {
        bool new_letter = ((unsigned char)*p & 0xC0) != 0x80;
        if (new_letter && shown == width - 1) {
            break;
        }
        if (new_letter) {
            shown++;
        }
        putchar(*p);
        p++;
    }
    fputs("…", stdout);
}

// The common part of ui_success / ui_error / ui_info
static void result_box(const char *color, const char *label, const char *fmt, va_list args)
{
    char message[512];
    vsnprintf(message, sizeof message, fmt, args);

    const int text_width = UI_WIDTH - 4;   // 2 spaces on each side

    printf("\n");
    ui_box_open(color);
    printf("%s│" ANSI_RESET "  %s" ANSI_BOLD, color, color);
    print_fit(label, text_width);
    printf(ANSI_RESET "  %s│" ANSI_RESET "\n", color);

    // the message, cut into lines of text_width at the spaces (or at '\n')
    const char *p = message;
    while (*p != '\0') {
        int len = (int)strlen(p);
        int take = len;

        const char *newline = strchr(p, '\n');
        if (newline != NULL && newline - p <= text_width) {
            take = (int)(newline - p);
        } else if (len > text_width) {
            take = text_width;
            while (take > 0 && p[take] != ' ') {
                take--;
            }
            if (take == 0) {
                take = text_width;          // one very long word: just cut it
            }
        }

        char line[UI_WIDTH + 1];
        snprintf(line, sizeof line, "%.*s", take, p);
        printf("%s│" ANSI_RESET "  ", color);
        print_fit(line, text_width);
        printf("  %s│" ANSI_RESET "\n", color);

        p += take;
        while (*p == ' ' || *p == '\n') {
            p++;
        }
    }

    ui_box_close(color);
}


/////////////////////////////////////////////////////////////////////////////////////////////////
///  Boxes
/////////////////////////////////////////////////////////////////////////////////////////////////

void ui_box_header(const char *title, const char *subtitle)
{
    printf("\n" ANSI_CYAN ANSI_BOLD);
    printf("┌");
    repeat("─", UI_WIDTH);
    printf("┐\n");
    printf("│  %-*s│\n", UI_WIDTH - 2, title);
    if (subtitle != NULL && subtitle[0] != '\0') {
        printf(ANSI_RESET ANSI_DIM ANSI_CYAN "│  %-*s│\n" ANSI_CYAN ANSI_BOLD, UI_WIDTH - 2, subtitle);
    }
    printf("└");
    repeat("─", UI_WIDTH);
    printf("┘\n" ANSI_RESET);
}

void ui_box_open(const char *color)
{
    printf("%s┌", color);
    repeat("─", UI_WIDTH);
    printf("┐" ANSI_RESET "\n");
}

void ui_box_line(const char *color, const char *fmt, ...)
{
    char text[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(text, sizeof text, fmt, args);
    va_end(args);

    int padding = UI_WIDTH - 2 - visible_len(text);
    if (padding < 0) {
        padding = 0;
    }
    printf("%s│" ANSI_RESET "  %s" ANSI_RESET, color, text);
    repeat(" ", padding);
    printf("%s│" ANSI_RESET "\n", color);
}

void ui_box_close(const char *color)
{
    printf("%s└", color);
    repeat("─", UI_WIDTH);
    printf("┘" ANSI_RESET "\n");
}


/////////////////////////////////////////////////////////////////////////////////////////////////
///  Result messages
/////////////////////////////////////////////////////////////////////////////////////////////////

void ui_success(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    result_box(ANSI_GREEN, "> SUCCESS", fmt, args);
    va_end(args);
}

void ui_error(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    result_box(ANSI_RED, "! FAILED", fmt, args);
    va_end(args);
}

void ui_info(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    result_box(ANSI_YELLOW, "i NOTICE", fmt, args);
    va_end(args);
}

void ui_inline_error(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    printf(ANSI_RED "  ! ");
    vprintf(fmt, args);
    printf(ANSI_RESET "\n");
    va_end(args);
}

void ui_log_warning(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    fprintf(stderr, ANSI_YELLOW "  ! ");
    vfprintf(stderr, fmt, args);
    fprintf(stderr, ANSI_RESET "\n");
    va_end(args);
}

void ui_option(int number, const char *label)
{
    printf("    " ANSI_CYAN "%d" ANSI_RESET "  %s\n\n", number, label);
}


/////////////////////////////////////////////////////////////////////////////////////////////////
///  Tables
/////////////////////////////////////////////////////////////////////////////////////////////////

void ui_table_rule(const int *widths, int columns, int position)
{
    const char *left  = (position == UI_TOP) ? "┌" : (position == UI_MIDDLE) ? "├" : "└";
    const char *mid   = (position == UI_TOP) ? "┬" : (position == UI_MIDDLE) ? "┼" : "┴";
    const char *right = (position == UI_TOP) ? "┐" : (position == UI_MIDDLE) ? "┤" : "┘";

    printf(ANSI_CYAN "%s", left);
    for (int i = 0; i < columns; i++) {
        repeat("─", widths[i] + 2);
        printf("%s", (i < columns - 1) ? mid : right);
    }
    printf(ANSI_RESET "\n");
}

void ui_table_cell(const char *text, int width, const char *color)
{
    printf(ANSI_CYAN "│" ANSI_RESET " ");
    if (color != NULL) {
        printf("%s", color);
    }
    print_fit(text, width);
    printf(ANSI_RESET " ");
}

void ui_table_end_row(void)
{
    printf(ANSI_CYAN "│" ANSI_RESET "\n");
}

void ui_progress_bar(char *out, int out_size, double percent, int length)
{
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }
    int filled = (int)(percent * length / 100.0 + 0.5);

    out[0] = '\0';
    for (int i = 0; i < length; i++) {
        strncat(out, (i < filled) ? "█" : "░", out_size - strlen(out) - 1);
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////
///  After every operation
/////////////////////////////////////////////////////////////////////////////////////////////////

int ui_next_action(void)
{
    const int w = (UI_WIDTH - 4) / 2;     // two boxes side by side, same total width as the menu

    printf("\n" ANSI_BOLD "  What would you like to do next?\n\n" ANSI_RESET);

    printf(ANSI_CYAN "┌");  repeat("─", w); printf("┐  ");
    printf(ANSI_RED  "┌");  repeat("─", w); printf("┐\n");

    printf(ANSI_CYAN "│" ANSI_RESET "  " ANSI_CYAN ANSI_BOLD "1" ANSI_RESET "  %-*s" ANSI_CYAN "│  ", w - 5, "Show the menu");
    printf(ANSI_RED  "│" ANSI_RESET "  " ANSI_RED  ANSI_BOLD "0" ANSI_RESET "  %-*s" ANSI_RED  "│\n", w - 5, "Save & Quit");

    printf(ANSI_CYAN "└");  repeat("─", w); printf("┘  ");
    printf(ANSI_RED  "└");  repeat("─", w); printf("┘\n\n" ANSI_RESET);

    return read_int_range("Your choice: ", 0, 1);
}
