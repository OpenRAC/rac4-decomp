/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/crypto/date_record_normalise_to_utc.c at c1569ddd. */

typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u16 pad[3];
    s16 offset;
} DateTime;

/* days per month, indexed 1..12 */
extern s32 days_in_month_by_number[];


/* Applies the minute offset at 0x10 to the date and time, carrying into hour, day, month and year;
   returns 0x804 when the year reaches 10000. */
s32 date_record_normalise_to_utc(DateTime *t) {
    s32 year;
    s32 month;
    s32 day;
    s32 hour;
    s32 minute;

    if (t->offset == 0) {
        return 0;
    }
    minute = t->minute;
    hour = t->hour;
    year = t->year;
    month = t->month;
    day = t->day;
    minute -= t->offset % 60;
    hour -= t->offset / 60;
    if (minute < 0) {
        minute += 60;
        hour--;
    } else if (minute >= 60) {
        minute -= 60;
        hour++;
    }
    if (hour < 0) {
        hour += 24;
        day--;
        if (day <= 0) {
            month--;
            if (month <= 0) {
                month += 12;
                year--;
            }
            if ((year & 3) == 0 && month == 2) {
                day += 29;
            } else {
                day += days_in_month_by_number[month];
            }
        }
    } else if (hour >= 24) {
        hour -= 24;
        day++;
        if ((year & 3) != 0 || month != 2 ? day > days_in_month_by_number[month] : day >= 30) {
            if ((year & 3) != 0 || month != 2) {
                day -= days_in_month_by_number[month];
            } else {
                day -= 29;
            }
            month++;
            if (month >= 13) {
                year++;
                month -= 12;
                if (year >= 10000) {
                    return 0x804;
                }
            }
        }
    }
    t->year = year;
    t->month = month;
    t->day = day;
    t->hour = hour;
    t->minute = minute;
    t->offset = 0;
    return 0;
}
