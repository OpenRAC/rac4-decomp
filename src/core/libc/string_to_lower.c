/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 libc_ctype_table[];
extern s32 func_0011A180(s8);

/* Converts every uppercase letter of a string to lowercase in place and returns the string. */
s8 *string_to_lower(s8 *str) {
    s8 *p;
    s8 c;

    p = str;
    if (*p != 0) {
        do {
            c = *p;
            if (libc_ctype_table[c] & 1) {
                *p = func_0011A180(c);
            }
            p++;
        } while (*p != 0);
    }
    return str;
}
