/* cflags: -fno-opt-stack -mcheck-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char *string_reverse(char *);
extern u8 digit_chars[];

/* Writes a 32-bit value as text in the given radix into buf and returns it. Negative values get
   a minus sign; only radix 10 negates the value first. */
char *int_to_string(s32 value, char *buf, u32 radix) {
    s32 i;
    u32 negative = (u32)value >> 31;
    u32 magnitude = value;

    if (negative && radix == 10) {
        magnitude = -value;
    }
    i = 0;
    do {
        buf[i++] = digit_chars[magnitude % radix];
        magnitude /= radix;
    } while (magnitude != 0);
    if (negative) {
        buf[i++] = '-';
    }
    buf[i] = 0;
    return string_reverse(buf);
}
