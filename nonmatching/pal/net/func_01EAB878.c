/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/492 (1 words differ).
 * First differing word at +0x28.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EAB878 nonmatching/pal/net/func_01EAB878.c --diff
 */
#include "common.h"
typedef struct {
    u32 ms, sec, min, hour, day, month, year, unused, tick;
} Time;
extern u8 D_00168C22;
extern Time D_001B2478;
extern s32 func_01EAB700(void);
extern s32 func_01EAB228(void *);
s32 func_01EAB878(Time *out) {
    Time t;
    u32 now;
    if (!out)
        return 2;
    if (!D_00168C22) {
        if (func_01EAB700())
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
        if (func_01EAB700())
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
