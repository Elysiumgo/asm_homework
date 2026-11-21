#ifndef CALENDAR_H
#define CALENDAR_H

int is_leap(int year);
int days_in_month(int year, int month);
int first_weekday(int year, int month);
void print_calendar(int year, int month);

#endif
