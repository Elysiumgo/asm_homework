#include <string.h>
#include "payroll.h"
unsigned char records[21][16];
static const char years[] = "197519761977197819791980198119821983198419851986198719881989199019911992199319941995";
static const uint32_t incomes[21] = {
16,22,382,1356,2390,8000,16000,24486,50065,97479,140417,
197514,345980,590827,803530,1183000,1843000,2759000,3753000,4649000,5937000};
static const uint16_t counts[21] = {
3,7,9,13,28,38,130,220,476,778,1001,1442,2258,2793,4037,5635,8226,11542,14430,15257,17800};
void build_table(void) {
    for (int i = 0; i < 21; ++i) {
        uint16_t average = (uint16_t)(incomes[i] / counts[i]);
        memset(records[i], ' ', 16);
        memcpy(records[i], years + i * 4, 4);
        memcpy(records[i] + 5, &incomes[i], 4);
        memcpy(records[i] + 10, &counts[i], 2);
        memcpy(records[i] + 13, &average, 2);
    }
}
