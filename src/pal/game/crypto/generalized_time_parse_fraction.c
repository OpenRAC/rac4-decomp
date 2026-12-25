/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050F358. */
#include "common.h"
#include "names/pal/game.h"

typedef struct DateRecord {
    char pad0[8];
    u16 minute;
    u16 second;
    s32 microseconds;
} DateRecord;

/* Reads up to six fraction digits starting at *pos, scaled to millionths, and distributes them
   by mode: 1 is a fraction of an hour (fills minute and second), 2 of a minute (second and
   microseconds), 3 of a second. Returns 0 or 0x804. */
s32 generalized_time_parse_fraction(DateRecord *date, u8 *text, u32 length, u32 *pos, u32 unit) {
    u32 i;
    u32 start;
    u32 fraction;
    s32 error;
    u32 digits;

    i = *pos;
    fraction = 0;
    start = i;
    error = 0;

    if (i < length) {
        do {
            if ((u8)(text[i] - '0') < 10) {
                fraction = fraction * 10 + (text[i] - '0');
            } else {
                if (text[i] == '+' || text[i] == '-' || text[i] == 'Z') {
                    break;
                }
                return 0x804;
            }
            i++;
        } while (i < length);
    }
    digits = i - start;
    if (digits >= 7) {
        return 0x804;
    }
    if (digits < 6) {
        do {
            fraction *= 10;
            digits++;
        } while (digits < 6);
    }
    *pos = i;
    switch (unit) {
    case 1:
        fraction = (s32)((u64)(fraction % 1000000) * 3600);
        date->minute = fraction / 60;
        date->second = fraction % 60;
        break;
    case 2:
        fraction = (s32)((u64)(fraction % 1000000) * 60);
        date->second = fraction / 60;
        date->microseconds = fraction % 60;
        break;
    case 3:
        date->microseconds = fraction;
        break;
    default:
        error = 0x804;
        break;
    }
    return error;
}
