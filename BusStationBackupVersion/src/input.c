#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>




///////////////////////////////////////////////////////////////////////////////////////////////
///  Some static helper funcs  TIME RELATED
////////////////////////////////////////////////////////////////////////////////////////////


static bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int days_in_month(int year, int month) {
    switch (month) {
        case 2:
            return is_leap_year(year) ? 29 : 28;
        case 4: case 6: case 9: case 11:
            return 30;
        default:
            return 31;
    }
}

static bool is_valid_date(int year, int month, int day) {
    return day >= 1 && day <= days_in_month(year, month);
}


///////////////////////////////////////////////////////////////////////////////////////////
///  Input Funcs
/////////////////////////////////////////////////////////////////////////////////////////////




void clear_input_buffer(void) { // removes leftover characters and '\n'
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int read_int(const char *prompt) {
    int value = 0;


        while (1) {
        printf("%s", prompt);
        int result = scanf("%d", &value);
        if (result == EOF) {
            printf("\nInput closed.\n");
            exit(1);
        }
        if (result == 1) {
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
        int result = scanf(" %199[^\n]", temp);
        if (result == EOF) {   
            printf("\nInput closed.\n");
            exit(1);
        }
        if (result == 1) {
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
    t.year  = read_int_range("Year: ", 2026, 2100);
    t.month = read_int_range("Month (1-12): ", 1, 12);

    while (1) {
        t.day = read_int_range("Day (1-31): ", 1, 31);
        if (is_valid_date(t.year, t.month, t.day)) {
            break;
        }
        printf("Month %d of %d has only %d days.\n",
               t.month, t.year, days_in_month(t.year, t.month));
    }

    t.hours   = read_int_range("Hours (0-23): ", 0, 23);
    t.minutes = read_int_range("Minutes (0-59): ", 0, 59);

    return t;
}

