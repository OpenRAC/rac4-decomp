/* cflags: -mcheck-zero-division */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u16 month_day_offsets[];

/* Returns the day of the year of a date: the days before the month (leap years accounted for)
   plus the day. */
s32 calendar_day_of_year(s32 year, s32 month, s32 day) {
    u8 *days_before_month = (u8 *)month_day_offsets;
    s32 leap = 0;
    month = month * 2;
    if (!(year & 3)) {
        if ((year % 100) != 0 || (year % 400) == 0) leap = 1;
    }
    return *(u16 *)(days_before_month + (leap * 0x1A + month)) + day;
}
