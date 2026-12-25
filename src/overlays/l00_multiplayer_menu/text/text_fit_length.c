#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern s32 func_L00_005BDC90(s32 arg0, s32 arg1, f32 arg2);
extern s32 text_exceeds_width(s32 arg0, f32 fparg0, s32 arg1);

/* Returns how many characters of the text fit in the width together with a suffix: the full
   length when it already fits, never below 0. */
s32 text_fit_length(s32 text, s32 limit, s32 suffix, f32 scale)
{
    s32 suffix_width;
    s32 length;

    length = libc_strlen((u8 *)text);
    if (text_exceeds_width(text, scale, limit) != 0) {
        suffix_width = func_L00_005BDC90(suffix, libc_strlen((u8 *)suffix), scale);
        do {
            length -= 1;
        } while (limit < (func_L00_005BDC90(text, length, scale) + suffix_width));
    }
    return (length > -1) ? length : 0;
}
