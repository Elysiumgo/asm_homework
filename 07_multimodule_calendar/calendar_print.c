#include <stdio.h>
#include "calendar.h"

static const char *const month_names[12] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

void print_calendar(int year, int month) {
    int first = first_weekday(year, month);
    int days = days_in_month(year, month);
    printf("\n%d %s\n", year, month_names[month - 1]);
    puts("Su Mo Tu We Th Fr Sa");
    for (int column = 0; column < first; ++column) {
        printf("   ");
    }
    for (int day = 1, column = first; day <= days; ++day) {
        printf("%2d ", day);
        if (++column == 7) {
            putchar('\n');
            column = 0;
        }
        if (day == days && column != 0) {
            putchar('\n');
        }
    }
}
