#include "common.h"
#include "names/core.h"
#include "names/game.h"
s32 libc_atof(u8 *);
f32 func_00131628(s32);

/* Converts the number at text to a float in *value and returns a pointer past its digits, dots
   and minus signs. */
u8 *string_parse_float(u8 *text, f32 *value) {
    s32 c;

    *value = func_00131628(libc_atof(text));
    while (c = *text, (u32)(c - '0') < 10 || (u8)c == '.' || (u8)c == '-') {
        text++;
    }
    return text;
}
