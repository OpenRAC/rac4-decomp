#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 libc_ctype_table[];

// For each character of a NUL-terminated byte string, subtract 0x20 when the
// character's entry in the table at 0x191F01 has bit 0x02 set, else keep it.
void mp_news_uppercase(s32 news, u8 *text) {
    u8 *p = text;
    u8 c;
    s32 upper;

    while (*p != 0) {
        c = *p;
        upper = c - 0x20;
        if ((libc_ctype_table[c] & 2) == 0) {
            upper = c;
        }
        *p = upper;
        p += 1;
    }
}
