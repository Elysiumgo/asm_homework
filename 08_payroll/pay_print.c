#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include "payroll.h"
void show_table(void) {
    for (int i = 0; i < 21; ++i) {
        uint32_t income;
        uint16_t count, average;
        memcpy(&income, records[i] + 5, 4);
        memcpy(&count, records[i] + 10, 2);
        memcpy(&average, records[i] + 13, 2);
        printf("%.4s        %-12" PRIu32 "%-12u%u\n",
               (const char *)records[i], income, (unsigned)count, (unsigned)average);
    }
}
