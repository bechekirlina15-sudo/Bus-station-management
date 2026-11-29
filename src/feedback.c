#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "feedback.h"
#include "data.h"
#include "input.h"   // read_string
#include "ui.h"


// Client option 6
void add_feed_back(void)
{
    ui_box_header("ADD FEEDBACK", "Tell us about your experience (one line, max 199 chars)");
    printf("\n");

    char message[FEEDBACK_MAX];
    read_string("Your feedback: ", message, sizeof(message));

    // "a" append we add a line at the end and keep the old feedback
    FILE *file = fopen(FILE_FEEDBACK, "a");
    if (file == NULL) {
        ui_error("Sorry, your feedback could not be saved (cannot open %s).", FILE_FEEDBACK);
        return;
    }

    const char *user = (current_username[0] != '\0') ? current_username : "anonymous";
    fprintf(file, "%s;%s\n", user, message);
    fclose(file);

    ui_success("Thank you, %s! Your feedback was saved.", user);
}


// Optional worker option

static const int FB_COLS[] = { 3, 14, 34 };


static void print_feedback_row(int number, const char *user, const char *message)
{
    char num[16];
    snprintf(num, sizeof num, "%d", number);

    const int w = FB_COLS[2];
    const char *p = message;
    bool first = true;

    do {
        int len = (int)strlen(p);
        int take = len;
        if (len > w) {                       // cut at the last space that fits
            take = w;
            while (take > 0 && p[take] != ' ') {
                take--;
            }
            if (take == 0) {
                take = w;
            }
        }

        char part[FEEDBACK_MAX];
        snprintf(part, sizeof part, "%.*s", take, p);

        ui_table_cell(first ? num  : "", FB_COLS[0], ANSI_CYAN ANSI_BOLD);
        ui_table_cell(first ? user : "", FB_COLS[1], ANSI_BOLD);
        ui_table_cell(part, FB_COLS[2], NULL);
        ui_table_end_row();

        p += take;
        while (*p == ' ') {
            p++;
        }
        first = false;
    } while (*p != '\0');
}

void show_feedback(void)
{
    ui_box_header("CUSTOMER FEEDBACK", "What clients said about the station");

    FILE *file = fopen(FILE_FEEDBACK, "r");
    if (file == NULL) {
        ui_info("There is no feedback yet.");
        return;
    }

    char line[FEEDBACK_MAX + 128];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';   // remove the end of line
        if (line[0] == '\0') {
            continue;                          // skip empty lines
        }

        // split at the FIRST ';' -> username | message format is necessary
        char *sep = strchr(line, ';');
        if (sep == NULL) {
            continue;                          // bad line
        }
        *sep = '\0';
        const char *user = line;
        const char *message = sep + 1;

        if (count == 0) {                      // table header
            printf("\n");
            ui_table_rule(FB_COLS, 3, UI_TOP);
            ui_table_cell("#",        FB_COLS[0], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("User",     FB_COLS[1], ANSI_YELLOW ANSI_BOLD);
            ui_table_cell("Feedback", FB_COLS[2], ANSI_YELLOW ANSI_BOLD);
            ui_table_end_row();
        }
        ui_table_rule(FB_COLS, 3, UI_MIDDLE);      // line under the header / between two feedbacks
        count++;
        print_feedback_row(count, user, message);
    }

    fclose(file);

    if (count == 0) {
        ui_info("There is no feedback yet.");
    } else {
        ui_table_rule(FB_COLS, 3, UI_BOTTOM);
        ui_success("%d feedback message(s) displayed.", count);
    }
}
