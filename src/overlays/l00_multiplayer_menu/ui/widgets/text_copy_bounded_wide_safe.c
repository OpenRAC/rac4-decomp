#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005BD768(const u8 *src, s32 index, s32 *state);

/* Copies a bounded byte string without splitting a two-byte character. */
void text_copy_bounded_wide_safe(u8 *dst, const u8 *src, s32 size) {
    s32 state = 0;
    s32 i = 0;
    u8 *out = dst;
    s32 pairLimit = size - 1;
    s32 pair;
    const u8 *in;
    u8 ch;

    goto test;
    do {
        if (pair == 0) {
            *out = ch;
        } else {
            if (i >= pairLimit) {
                break;
            }
            *out = ch;
            i++;
            out[1] = in[1];
            out++;
        }
        out++;
        i++;
    test:
        if (i >= size) {
            return;
        }
        pair = func_L00_005BD768(src, i, &state);
        in = src + i;
        ch = *in;
    } while (ch != 0);

    if (i < size) {
        dst[i] = 0;
    }
}
