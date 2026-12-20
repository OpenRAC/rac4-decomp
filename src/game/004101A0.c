/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/004101A0.c, with the US names. */
#include "common.h"

typedef struct { s32 cap; s32 n; u64 *d; } S;

extern void func_00403308(void *, s32, s32);
extern void *func_004033B0(s32);
extern s32 func_0040F0C0(S *);
extern s32 func_004102F8(s32);
extern s32 func_00410338(S *, s32, s32, s32 *, s32 *);

/* Splits the bit length of a number into windows: allocates a table of (size, value) pairs and fills it. */
s32 func_004101A0(S *a, s32 *width, s32 **table, s32 *count, s32 *maxOut)
{
    s32 bits;
    s32 i;
    s32 max;
    s32 r;
    s32 w;
    s32 *p;
    s32 len;
    s32 val;

    max = 0;
    for (;;) {
        if (*table != 0) {
            r = 0x104;
            break;
        }
        bits = func_0040F0C0(a);
        w = func_004102F8(bits);
        *width = w;
        *count = (bits + w - 2) / w * 2 + 2;
        p = func_004033B0(*count * 4);
        *table = p;
        if (p == 0) {
            *count = 0;
            r = 0x100;
            break;
        }
        func_00403308(p, 0, *count << 2);
        i = 0;
        bits -= 2;
        do {
            r = func_00410338(a, bits, *width, &len, &val);
            if (r != 0) {
                break;
            }
            bits -= len;
            (*table)[i] = len;
            (*table)[i + 1] = val;
            if (max < val) {
                max = val;
            }
            i += 2;
        } while (bits >= 0);
        break;
    }
    *maxOut = max;
    return r;
}
