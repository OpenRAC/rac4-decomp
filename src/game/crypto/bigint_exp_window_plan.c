/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/crypto/bigint_exp_window_plan.c, with the US names. */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;

extern void mem_set_checked(void *, s32, s32);
extern void *lib_malloc(s32);
extern s32 bigint_bit_length(BigInt *);
extern s32 bigint_window_size(s32);
extern s32 bigint_next_window(BigInt *, s32, s32, s32 *, s32 *);

/* Splits the bit length of a number into windows: allocates a table of (size, value) pairs and fills it. */
s32 bigint_exp_window_plan(BigInt *exponent, s32 *width, s32 **plan, s32 *count, s32 *max_window)
{
    s32 bits;
    s32 i;
    s32 largest;
    s32 error;
    s32 window_width;
    s32 *entries;
    s32 squarings;
    s32 multiplier;

    largest = 0;
    for (;;) {
        if (*plan != 0) {
            error = 0x104;
            break;
        }
        bits = bigint_bit_length(exponent);
        window_width = bigint_window_size(bits);
        *width = window_width;
        *count = (bits + window_width - 2) / window_width * 2 + 2;
        entries = lib_malloc(*count * 4);
        *plan = entries;
        if (entries == 0) {
            *count = 0;
            error = 0x100;
            break;
        }
        mem_set_checked(entries, 0, *count << 2);
        i = 0;
        bits -= 2;
        do {
            error = bigint_next_window(exponent, bits, *width, &squarings, &multiplier);
            if (error != 0) {
                break;
            }
            bits -= squarings;
            (*plan)[i] = squarings;
            (*plan)[i + 1] = multiplier;
            if (largest < multiplier) {
                largest = multiplier;
            }
            i += 2;
        } while (bits >= 0);
        break;
    }
    *max_window = largest;
    return error;
}
