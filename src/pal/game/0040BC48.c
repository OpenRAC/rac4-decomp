/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E0C8. */
#include "common.h"

extern s32 D_003CD3F0[];

s32 func_0040BC48__pal(u8 *out, s32 *outlen, u32 t) {
    s32 year;
    s8 leap;
    u32 cur;
    s32 month;
    s32 *tab;
    u32 mon;
    s32 day;
    s32 hour;
    s32 min;

    year = 70;
    for (;;) {
        cur = (year & 3) ? 31536000 : 31622400;
        if (t < cur)
            break;
        t -= cur;
        year++;
    }
    if (year >= 170) {
        return 0x804;
    }
    leap = year & 3;
    tab = D_003CD3F0;
    month = 1;
    for (;;) {
        mon = (leap == 0 && month == 2) ? 29 * 86400 : *tab * 86400;
        if (t < mon) {
            break;
        }
        t -= mon;
        tab++;
        month++;
    }
    if (year >= 100) {
        year -= 100;
    }
    day = t / 86400 + 1;
    t -= (day - 1) * 86400;
    hour = t / 3600;
    t -= hour * 3600;
    min = t / 60;
    t -= min * 60;
    out[0] = year / 10 + '0';
    out[1] = year % 10 + '0';
    out[2] = month / 10 + '0';
    out[3] = month % 10 + '0';
    out[4] = day / 10 + '0';
    out[5] = day % 10 + '0';
    out[6] = hour / 10 + '0';
    out[7] = hour % 10 + '0';
    out[8] = min / 10 + '0';
    out[9] = min % 10 + '0';
    out[10] = (s32)t / 10 + '0';
    out[11] = (s32)t % 10 + '0';
    out[12] = 'Z';
    *outlen = 13;
    return 0;
}
