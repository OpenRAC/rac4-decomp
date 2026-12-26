/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004ECB48). */
/* from glibc's mktime.c __mktime_internal (timegm part: probe against a 1970 tm) */
extern const u16 month_day_offsets[][13];

typedef struct {
    s32 tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_yday, tm_isdst;
} BrokenDownTime;

extern long calendar_seconds_difference(s32, s32, s32, s32, s32, void *);

/* Turns a broken-down UTC time into seconds since the start of 1970, folding months outside 0 to
   11 into the year and clamping seconds to 0 to 59. */
long calendar_epoch_seconds(s32 *fields) {
    BrokenDownTime *time = (BrokenDownTime *)fields;
    BrokenDownTime epoch;
    long seconds;
    s32 sec = time->tm_sec;
    s32 min = time->tm_min;
    s32 hour = time->tm_hour;
    s32 mday = time->tm_mday;
    s32 mon = time->tm_mon;
    s32 year_requested = time->tm_year;
    s32 mon_remainder = mon % 12;
    s32 negative_mon_remainder = mon_remainder < 0;
    s32 mon_years = mon / 12 - negative_mon_remainder;
    s32 year = year_requested + mon_years;
    s32 yday = ((month_day_offsets[((year + 1900) % 4 == 0 && ((year + 1900) % 100 != 0 || (year + 1900) % 400 == 0))]
                [mon_remainder + 12 * negative_mon_remainder]) + mday - 1);

    if (sec < 0)
        sec = 0;
    if (59 < sec)
        sec = 59;

    epoch.tm_year = 70;
    epoch.tm_yday = epoch.tm_hour = epoch.tm_min = epoch.tm_sec = 0;
    seconds = calendar_seconds_difference(year, yday, hour, min, sec, &epoch);
    return seconds;
}
