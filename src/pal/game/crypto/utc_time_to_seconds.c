/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E330. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 days_in_month_by_number[];

/* Parses a UTCTime string "YYMMDDhhmm[ss]" followed by Z or a +hhmm/-hhmm zone into seconds
   since 1970; years below 70 count as 20xx. Returns 0x801 for a malformed or out of range
   string. */
s32 utc_time_to_seconds(u32 *seconds, u8 *text, s32 length)
{
    s32 zone_minutes = 0;
    s32 zone_hours = 0;
    s32 year;
    s32 month;
    s32 day;
    s32 hour;
    s32 minute;
    s32 second;
    s32 pos;
    s32 sign;

    if ((u8)(text[0] - '0') >= 10 || (u8)(text[1] - '0') >= 10 || (u8)(text[2] - '0') >= 10 ||
        (u8)(text[3] - '0') >= 10 || (u8)(text[4] - '0') >= 10 || (u8)(text[5] - '0') >= 10 ||
        (u8)(text[6] - '0') >= 10 || (u8)(text[7] - '0') >= 10 || (u8)(text[8] - '0') >= 10 ||
        (u8)(text[9] - '0') >= 10) {
        return 0x801;
    }

    year = text[0] * 10 + text[1] - 528;
    month = text[2] * 10 + text[3] - 528;
    day = text[4] * 10 + text[5] - 528;
    hour = text[6] * 10 + text[7] - 528;
    minute = text[8] * 10 + text[9] - 528;
    if ((u8)(text[10] - '0') < 10) {
        if ((u8)(text[11] - '0') >= 10) return 0x801;
        second = text[10] * 10 + text[11] - 528;
        pos = 12;
    } else {
        second = 0;
        pos = 10;
    }

    if (year < 0 || year >= 100 || month <= 0 || month >= 13 || day <= 0 ||
        day > (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29) ||
        hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || second < 0 || second >= 60) {
        return 0x801;
    }

    sign = (s8)text[pos++];
    if (sign == '+' || sign == '-') {
        if ((u8)(text[pos] - '0') >= 10 || (u8)(text[pos + 1] - '0') >= 10 ||
            (u8)(text[pos + 2] - '0') >= 10 || (u8)(text[pos + 3] - '0') >= 10) {
            return 0x801;
        }
        zone_hours = (text[pos++] - '0') * 10;
        zone_hours = zone_hours + (text[pos++] - '0');
        zone_minutes = (text[pos++] - '0') * 10;
        zone_minutes = zone_minutes + (text[pos++] - '0');
        if (zone_hours < 0 || zone_hours >= 24 || zone_minutes < 0 || zone_minutes >= 60) return 0x801;
    } else if (sign != 'Z') {
        return 0x801;
    }
    if (pos != length) return 0x801;

    if (sign == '+') {
        hour -= zone_hours;
        minute -= zone_minutes;
    } else if (sign == '-') {
        hour += zone_hours;
        minute += zone_minutes;
    }
    if (year < 70) year += 100;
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
            day += (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29);
        }
    } else if (hour >= 24) {
        hour -= 24;
        day++;
        if (day > (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29)) {
            day -= (((year & 3) != 0 || month != 2) ? days_in_month_by_number[month] : 29);
            month++;
            if (month >= 13) {
                year++;
                month -= 12;
                if (year >= 170) return 0x801;
            }
        }
    }

    *seconds = (u32)second + minute * 60 + hour * 3600 + (day - 1) * 86400;
    for (; month >= 2; month--) {
        *seconds += (((year & 3) != 0 || month - 1 != 2) ? days_in_month_by_number[month - 1] : 29) * 86400;
    }
    while (year > 70) {
        *seconds += (((year - 1) & 3) != 0 ? 365 : 366) * 86400;
        year--;
    }
    return 0;
}
