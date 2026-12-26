/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AB10 (NTSC-U func_0013AB10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s8 d[12];
} ClockDate;

extern ClockDate calendar_month_days;

/* Advances the date in a clock record (day, month, two-digit year) by one day, with leap years
   every fourth year. */
void scf_add_day(u8 *clock)
{
    ClockDate month_days;
    s32 year;

    year = clock[7];
    month_days = calendar_month_days;
    clock[5]++;
    if ((year & 3) == 0) {
        month_days.d[1] = 29;
    }
    if (month_days.d[clock[6] - 1] < clock[5]) {
        clock[5] = 1;
        clock[6]++;
        if (clock[6] == 13) {
            if (clock[7] == 99) {
                clock[7] = 0;
            } else {
                clock[7]++;
            }
            clock[6] = 1;
        }
    }
}
