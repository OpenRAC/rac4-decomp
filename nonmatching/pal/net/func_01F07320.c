/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-strength-reduce -fno-gcse */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 136 / disc 140.
 *
 * The previous PAL draft had the same size verdict and used integer pointer arithmetic. This
 * draft uses a typed entry array and string parameters.
 *
 * p3.c gives SIZE ours 136 / disc 140. The PAL lookup reads only occupied records and returns
 * their value on the first matching name, or zero. With strength reduction disabled, the body
 * retains indexed addressing but combines the address calculation directly into s0 instead of
 * retail's v1 plus daddu. The saved entries/name registers swap and the final loop branch is
 * ordinary instead of likely. The baseline SN profile reaches the same total length as retail
 * but shifts 25 words. The existing 01F07300 wrapper forwards both incoming registers to the
 * lookup even though its C spelling uses old-style no-argument declarations; reconcile its
 * typed signature if adopting this function. Occupied slots must have valid names, and the
 * entry table must contain eight records.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01F07320 nonmatching/pal/net/func_01F07320.c --diff
 */
#include "common.h"

typedef struct {
    u32 value;
    const char *name;
} Entry;

extern s32 func_0011A8A0(const char *, const char *);

/* Return the value in the first matching occupied slot. */
u32 func_01F07320(Entry *entries, const char *name)
{
    s32 i = 0;
    u32 result = 0;

    do {
        Entry *entry = &entries[i];
        i++;
        if (entry->value != 0 && func_0011A8A0(entry->name, name) == 0)
            result = entry->value;
    } while (i < 8 && result == 0);
    return result;
}
