/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_yday, tm_isdst;
} BrokenDownTime;

/* Seconds between (year, yday, hour, min, sec) and the broken-down time base (1 if base is NULL). */
long calendar_seconds_difference(s32 year, s32 yday, s32 hour, s32 min, s32 sec, BrokenDownTime *base) {
    if (base == NULL) {
        return 1;
    } else {
        s32 a4 = (year >> 2) + (1900 >> 2) - !(year & 3);
        s32 b4 = (base->tm_year >> 2) + (1900 >> 2) - !(base->tm_year & 3);
        s32 a100 = a4 / 25 - (a4 % 25 < 0);
        s32 b100 = b4 / 25 - (b4 % 25 < 0);
        s32 a400 = a100 >> 2;
        s32 b400 = b100 >> 2;
        s32 leaps = (a4 - b4) - (a100 - b100) + (a400 - b400);
        long years = year - (long)base->tm_year;
        long days = 365 * years + leaps + (yday - base->tm_yday);
        return 60 * (60 * (24 * days + (hour - base->tm_hour)) + (min - base->tm_min)) + (sec - base->tm_sec);
    }
}
