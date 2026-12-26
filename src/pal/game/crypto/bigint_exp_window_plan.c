/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 cap; s32 n; u64 *d; } BigInt;

extern void mem_set_checked(void *, s32, s32);
extern void *lib_malloc(s32);
extern s32 bigint_bit_length(BigInt *);
extern s32 bigint_window_size(s32);
extern s32 bigint_next_window(BigInt *, s32, s32, s32 *, s32 *);

/* Splits the bit length of a number into windows: allocates a table of (size, value) pairs and fills it. */
s32 bigint_exp_window_plan(BigInt *a, s32 *width, s32 **table, s32 *count, s32 *maxOut)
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
        bits = bigint_bit_length(a);
        w = bigint_window_size(bits);
        *width = w;
        *count = (bits + w - 2) / w * 2 + 2;
        p = lib_malloc(*count * 4);
        *table = p;
        if (p == 0) {
            *count = 0;
            r = 0x100;
            break;
        }
        mem_set_checked(p, 0, *count << 2);
        i = 0;
        bits -= 2;
        do {
            r = bigint_next_window(a, bits, *width, &len, &val);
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
