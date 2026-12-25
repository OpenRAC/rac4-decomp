/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E0C8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 days_in_month_from_january[];

/* Writes a time in seconds since 1970 as a 13 character UTCTime string "YYMMDDhhmmssZ" and
   stores the string's length. Returns 0x804 from the year 2070 on. */
s32 utc_time_from_seconds(u8 *text, s32 *text_length, u32 seconds_left) {
    s32 year;
    s8 leap;
    u32 year_seconds;
    s32 month;
    s32 *month_days;
    u32 month_seconds;
    s32 day;
    s32 hour;
    s32 minute;

    year = 70;
    for (;;) {
        year_seconds = (year & 3) ? 31536000 : 31622400;
        if (seconds_left < year_seconds)
            break;
        seconds_left -= year_seconds;
        year++;
    }
    if (year >= 170) {
        return 0x804;
    }
    leap = year & 3;
    month_days = days_in_month_from_january;
    month = 1;
    for (;;) {
        month_seconds = (leap == 0 && month == 2) ? 29 * 86400 : *month_days * 86400;
        if (seconds_left < month_seconds) {
            break;
        }
        seconds_left -= month_seconds;
        month_days++;
        month++;
    }
    if (year >= 100) {
        year -= 100;
    }
    day = seconds_left / 86400 + 1;
    seconds_left -= (day - 1) * 86400;
    hour = seconds_left / 3600;
    seconds_left -= hour * 3600;
    minute = seconds_left / 60;
    seconds_left -= minute * 60;
    text[0] = year / 10 + '0';
    text[1] = year % 10 + '0';
    text[2] = month / 10 + '0';
    text[3] = month % 10 + '0';
    text[4] = day / 10 + '0';
    text[5] = day % 10 + '0';
    text[6] = hour / 10 + '0';
    text[7] = hour % 10 + '0';
    text[8] = minute / 10 + '0';
    text[9] = minute % 10 + '0';
    text[10] = (s32)seconds_left / 10 + '0';
    text[11] = (s32)seconds_left % 10 + '0';
    text[12] = 'Z';
    *text_length = 13;
    return 0;
}
