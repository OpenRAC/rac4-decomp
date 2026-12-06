/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004ECB48). */
/* from glibc's mktime.c __mktime_internal (timegm part: probe against a 1970 tm) */
extern const u16 D_004AE7F8[][13];

typedef struct {
    s32 tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_yday, tm_isdst;
} Type2;

extern long func_L00_00528A60(s32, s32, s32, s32, s32, void *);

long func_L00_00528948(s32 *arg) {
    Type2 *tp = (Type2 *)arg;
    Type2 tm;
    long t0;
    s32 sec = tp->tm_sec;
    s32 min = tp->tm_min;
    s32 hour = tp->tm_hour;
    s32 mday = tp->tm_mday;
    s32 mon = tp->tm_mon;
    s32 year_requested = tp->tm_year;
    s32 mon_remainder = mon % 12;
    s32 negative_mon_remainder = mon_remainder < 0;
    s32 mon_years = mon / 12 - negative_mon_remainder;
    s32 year = year_requested + mon_years;
    s32 yday = ((D_004AE7F8[((year + 1900) % 4 == 0 && ((year + 1900) % 100 != 0 || (year + 1900) % 400 == 0))]
                [mon_remainder + 12 * negative_mon_remainder]) + mday - 1);

    if (sec < 0)
        sec = 0;
    if (59 < sec)
        sec = 59;

    tm.tm_year = 70;
    tm.tm_yday = tm.tm_hour = tm.tm_min = tm.tm_sec = 0;
    t0 = func_L00_00528A60(year, yday, hour, min, sec, &tm);
    return t0;
}
