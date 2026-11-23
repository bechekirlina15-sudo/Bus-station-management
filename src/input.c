
#include "input.h"
#include <stdio.h>
#include <string.h>

void clear_input_buffer(void) { // removes leftover characters and '\n'
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int read_int(const char *prompt) {
    int value = 0;

    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) { // means the value is valid
            clear_input_buffer();
            return value;
        }
        printf("Please enter a valid number.\n");
        clear_input_buffer();
    }
}

int read_int_range(const char *prompt, int min, int max) {
    int value = 0;

    while (1) {
        value = read_int(prompt);
        if (value >= min && value <= max) {
            return value;
        }
        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

void read_string(const char *prompt, char *buffer, int size) {
    char temp[200];

    if (buffer == NULL || size <= 0) {
        return;
    }

    while (1) {
        printf("%s", prompt);
        if (scanf(" %199[^\n]", temp) == 1) { // means successful
            clear_input_buffer();
            strncpy(buffer, temp, size - 1);
            buffer[size - 1] = '\0';
            return;
        }
        printf("Input cannot be empty.\n");
        clear_input_buffer();
    }
}

Time read_time(const char *prompt) {
    Time t = {0};

    printf("%s\n", prompt);
    t.year = read_int_range("Year: ", 2026, 2100);
    t.month = read_int_range("Month (1-12): ", 1, 12);
    t.day = read_int_range("Day (1-31): ", 1, 31);
    t.hours = read_int_range("Hours (0-23): ", 0, 23);
    t.minutes = read_int_range("Minutes (0-59): ", 0, 59);

    return t;
}