/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E330. */
#include "common.h"

extern s32 D_003CD3EC[];

s32 func_0040BEB0__pal(u32 *out, u8 *str, s32 len)
{
    s32 tzMin = 0;
    s32 tzHour = 0;
    s32 year;
    s32 month;
    s32 day;
    s32 hour;
    s32 minute;
    s32 second;
    s32 idx;
    s32 sign;

    if ((u8)(str[0] - '0') >= 10 || (u8)(str[1] - '0') >= 10 || (u8)(str[2] - '0') >= 10 ||
        (u8)(str[3] - '0') >= 10 || (u8)(str[4] - '0') >= 10 || (u8)(str[5] - '0') >= 10 ||
        (u8)(str[6] - '0') >= 10 || (u8)(str[7] - '0') >= 10 || (u8)(str[8] - '0') >= 10 ||
        (u8)(str[9] - '0') >= 10) {
        return 0x801;
    }

    year = str[0] * 10 + str[1] - 528;
    month = str[2] * 10 + str[3] - 528;
    day = str[4] * 10 + str[5] - 528;
    hour = str[6] * 10 + str[7] - 528;
    minute = str[8] * 10 + str[9] - 528;
    if ((u8)(str[10] - '0') < 10) {
        if ((u8)(str[11] - '0') >= 10) return 0x801;
        second = str[10] * 10 + str[11] - 528;
        idx = 12;
    } else {
        second = 0;
        idx = 10;
    }

    if (year < 0 || year >= 100 || month <= 0 || month >= 13 || day <= 0 ||
        day > (((year & 3) != 0 || month != 2) ? D_003CD3EC[month] : 29) ||
        hour < 0 || hour >= 24 || minute < 0 || minute >= 60 || second < 0 || second >= 60) {
        return 0x801;
    }

    sign = (s8)str[idx++];
    if (sign == '+' || sign == '-') {
        if ((u8)(str[idx] - '0') >= 10 || (u8)(str[idx + 1] - '0') >= 10 ||
            (u8)(str[idx + 2] - '0') >= 10 || (u8)(str[idx + 3] - '0') >= 10) {
            return 0x801;
        }
        tzHour = (str[idx++] - '0') * 10;
        tzHour = tzHour + (str[idx++] - '0');
        tzMin = (str[idx++] - '0') * 10;
        tzMin = tzMin + (str[idx++] - '0');
        if (tzHour < 0 || tzHour >= 24 || tzMin < 0 || tzMin >= 60) return 0x801;
    } else if (sign != 'Z') {
        return 0x801;
    }
    if (idx != len) return 0x801;

    if (sign == '+') {
        hour -= tzHour;
        minute -= tzMin;
    } else if (sign == '-') {
        hour += tzHour;
        minute += tzMin;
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
            day += (((year & 3) != 0 || month != 2) ? D_003CD3EC[month] : 29);
        }
    } else if (hour >= 24) {
        hour -= 24;
        day++;
        if (day > (((year & 3) != 0 || month != 2) ? D_003CD3EC[month] : 29)) {
            day -= (((year & 3) != 0 || month != 2) ? D_003CD3EC[month] : 29);
            month++;
            if (month >= 13) {
                year++;
                month -= 12;
                if (year >= 170) return 0x801;
            }
        }
    }

    *out = (u32)second + minute * 60 + hour * 3600 + (day - 1) * 86400;
    for (; month >= 2; month--) {
        *out += (((year & 3) != 0 || month - 1 != 2) ? D_003CD3EC[month - 1] : 29) * 86400;
    }
    while (year > 70) {
        *out += (((year - 1) & 3) != 0 ? 365 : 366) * 86400;
        year--;
    }
    return 0;
}
