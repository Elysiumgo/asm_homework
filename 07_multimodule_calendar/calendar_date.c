#include "calendar.h"

static const int month_days[12] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

int is_leap(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

int days_in_month(int year, int month) {
    int days = month_days[month - 1];
    return days + (month == 2 && is_leap(year));
}

int first_weekday(int year, int month) {
    int weekday = 1;
    for (int current_year = 1900; current_year < year; ++current_year) {
        weekday = (weekday + 1 + is_leap(current_year)) % 7;
    }
    for (int current_month = 1; current_month < month; ++current_month) {
        weekday = (weekday + days_in_month(year, current_month)) % 7;
    }
    return weekday;
}
