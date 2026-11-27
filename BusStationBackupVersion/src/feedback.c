#include <stdio.h>
#include <string.h>

#include "feedback.h"
#include "data.h"    // current_username, FILE_FEEDBACK
#include "input.h"   // read_string


// Client option 6
void add_feed_back(void)
{
    char message[FEEDBACK_MAX];
    read_string("Your feedback: ", message, sizeof(message));

    // "a" = append: we add a line at the end and keep the old feedback
    FILE *file = fopen(FILE_FEEDBACK, "a");
    if (file == NULL) {
        perror(FILE_FEEDBACK);
        return;
    }

    const char *user = (current_username[0] != '\0') ? current_username : "anonymous";
    fprintf(file, "%s;%s\n", user, message);
    fclose(file);

    printf("Thank you, your feedback was saved.\n");
}


// Optional worker option
void show_feedback(void)
{
    FILE *file = fopen(FILE_FEEDBACK, "r");
    if (file == NULL) {
        printf("No feedback yet.\n");
        return;
    }

    char line[FEEDBACK_MAX + 128];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';   // remove the end of line
        if (line[0] == '\0') {
            continue;                          // skip empty lines
        }

        // split at the FIRST ';' -> username | message
        char *sep = strchr(line, ';');
        if (sep == NULL) {
            continue;                          // bad line
        }
        *sep = '\0';
        const char *user = line;
        const char *message = sep + 1;

        if (count == 0) {
            printf("%-20s %s\n", "User", "Feedback");
            printf("--------------------------------------------------------------------\n");
        }
        printf("%-20s %s\n", user, message);
        count++;
    }

    fclose(file);

    if (count == 0) {
        printf("No feedback yet.\n");
    } else {
        printf("%d feedback message(s).\n", count);
    }
}
