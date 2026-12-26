/* cflags: -O2 -G0 */
/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
typedef struct { u8 days[12]; } __attribute__((packed)) MonthLengths;
typedef struct { u8 pad[5]; u8 day, month, year; } ClockRecord;
extern MonthLengths calendar_month_days;
/* Decrement the date using the month lengths. */
void scf_sub_day(ClockRecord *arg0) {
    MonthLengths var1 = calendar_month_days;
    arg0->day--;
    if ((arg0->year & 3) == 0) var1.days[1] = 29;
    if (arg0->day == 0) {
        arg0->month--;
        if (arg0->month == 0) {
            if (arg0->year == 0) arg0->year = 99;
            else arg0->year--;
            arg0->month = 12;
        }
        arg0->day = var1.days[arg0->month - 1];
    }
}
