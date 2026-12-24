/* cflags: @ee296 -O2 -G0 */
/* The caller only matches when the clock reader is compiled in the same file. */
#include "common.h"
typedef struct {
    u32 ms, sec, min, hour, day, month, year, unused, tick;
} Time;
extern u8 D_00168C22;
extern Time D_001B2478;
extern s32 func_01EAB228(void *);
extern s32 func_0012BF10(const char *, s32, void *, s32, void *, s32);
extern void func_00155A98__pal(void *);
extern char D_00196648[];

/* Reads the console's clock (packed BCD) into D_001B2478. */
s32 func_01EAB700__pal(void) {
    u8 buf[8];

    if (func_0012BF10(D_00196648, 0x430C, 0, 0, buf, 8) < 0) {
        return 0x640;
    }
    func_00155A98__pal(buf);
    D_001B2478.ms = 0;
    D_001B2478.sec = (buf[1] >> 4) * 10 + (buf[1] & 0xF);
    D_001B2478.min = (buf[2] >> 4) * 10 + (buf[2] & 0xF);
    D_001B2478.hour = (buf[3] >> 4) * 10 + (buf[3] & 0xF);
    D_001B2478.day = (buf[5] >> 4) * 10 + (buf[5] & 0xF);
    D_001B2478.month = (buf[6] >> 4) * 10 + (buf[6] & 0xF);
    D_001B2478.year = (buf[7] >> 4) * 10 + (buf[7] & 0xF);
    return func_01EAB228(&D_001B2478.tick) == 0 ? 0 : 0x640;
}

s32 func_01EAB878__pal(Time *out) {
    Time t;
    u32 now;
    if (!out)
        return 2;
    if (!D_00168C22) {
        if (func_01EAB700__pal())
            return 0x640;
        D_00168C22 = 1;
    }
    t = D_001B2478;
    if (func_01EAB228(&now))
        return 0x640;
    t.ms += now - D_001B2478.tick;
    t.sec += t.ms / 1000;
    t.ms %= 1000;
    t.min += t.sec / 60;
    t.sec %= 60;
    t.hour += t.min / 60;
    t.min %= 60;
    if (t.hour >= 24) {
        if (func_01EAB700__pal())
            return 0x640;
        t = D_001B2478;
    }
    out->year = t.year;
    out->month = t.month;
    out->day = t.day;
    out->hour = t.hour;
    out->min = t.min;
    out->sec = t.sec;
    out->ms = t.ms;
    out->tick = t.tick;
    return 0;
}
