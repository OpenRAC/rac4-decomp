#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_strlen(void *);
s32 func_L00_005BDC90(void *, s32, f32);

// Shorten the text in place until func_L00_005BDC90 says it fits in limit at
// the given scale: drop the last character, or both bytes of a pair whose high
// bit is set, and terminate it. Returns the resulting length, or -1 for a null
// text.
s32 text_truncate_to_width(s32 unused0, u8 *text, s32 limit, f32 scale) {
    s32 length;
    (void)unused0;
    if (text == 0) return -1;
    length = libc_strlen(text);
    while (length > 0 && limit > 0) {
        if (limit >= func_L00_005BDC90(text, length, scale)) break;
        length--;
        if (length > 0 && (text[length - 1] & 0x80) != 0) {
            length--;
            text[length] = 0;
        }
    }
    return length;
}
