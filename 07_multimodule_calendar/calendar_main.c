#include <stdio.h>
#include "calendar.h"

int main(void) {
    int year;
    int month;
    printf("Please input year (1900-2099): ");
    if (scanf("%d", &year) != 1 || year < 1900 || year > 2099) {
        puts("Invalid year. Please enter 1900-2099.");
        return 1;
    }
    printf("Please input month (1-12): ");
    if (scanf("%d", &month) != 1 || month < 1 || month > 12) {
        puts("Invalid month. Please enter 1-12.");
        return 1;
    }
    print_calendar(year, month);
    return 0;
}
