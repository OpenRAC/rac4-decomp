/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 588 / disc 572.
 *
 * Stopped at 2 checks. p1.c produces MATCH at all 16 native PAL placements and the stock
 * PalChecker finds zero unresolved references and mismatches with the existing bindings. No
 * new data rows are required. The exact overlay counterpart func_L00_006FCB68 supplied the
 * loop structure. p1 uses the existing PAL state pointer and mapped random provider. The seed
 * setter 001633C8 writes its single input to the RNG state, from which 00163410 computes and
 * returns a value masked to 0x7FFF. The mapped bounded provider uses remainder, so a nonzero
 * compaction count guarantees a valid index in both local arrays.
 *
 * The direct main caller at 5470E8 passes 64 as the source entry count and reads the pointer
 * from the 00354630 object at offset 0x660 on the mode-3 route. The object is
 * runtime-initialized in BSS. A 64-element readable source with at least one entry different
 * from -1 is required. No nonempty check is visible at the call or before the first remainder.
 * The source population invariant has not been verified, so the byte match is provisional. The
 * p2 guard avoids division by zero for an empty compacted list but yields SIZE 588/572. The
 * extra branch is at the boundary before seeding and random selection. Find initialization or
 * validation of the selected source list to unblock p1.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_00546CC0 nonmatching/pal/shared/func_00546CC0.c --diff
 */
#include "pal/mask_state.h"

extern void *func_0011A518(void *, s32, u32);
extern void func_001633C8(s32);
extern s32 func_00472560(s32);


/* Picks a random valid entry from arg1, preferring the least-used ones */
s32 func_00546CC0(void *arg0, s32 *arg1, s32 arg2) {
    s32 list[64];
    s32 counts[64];
    s32 n;
    s32 i;
    s32 idx;
    s32 tries;
    s32 level;
    s32 result;
    s32 attempt;
    s32 start;

    n = 0;
    func_0011A518(list, -1, 0x100);
    func_0011A518(counts, 0, 0x100);
    for (i = 0; i < arg2; i++) {
        if (arg1[i] != -1) {
            list[n] = arg1[i];
            n++;
        }
    }
    if (n == 0) {
        return -1;
    }
    level = 0;
    func_001633C8(*(s32 *)(D_L00_0021E070 + 0x1BC));
    for (tries = 0; tries < 10; tries++) {
        result = -1;
        attempt = 0;
        for (;;) {
            do {
                idx = func_00472560(n);
                if (counts[idx] <= level) {
                    goto found;
                }
            } while (++attempt < 8);
        check:
            start = idx;
            if (result == -1) {
                for (idx = start + 1; idx < n; idx++) {
                    if (counts[idx] <= level) {
                        result = list[idx];
                        counts[idx]++;
                        break;
                    }
                }
            }
            if (result == -1) {
                for (idx = 0; idx < start; idx++) {
                    if (counts[idx] <= level) {
                        result = list[idx];
                        counts[idx]++;
                        break;
                    }
                }
            }
            if (result != -1) {
                goto done;
            }
            level++;
            attempt = 0;
            if (level >= 4) {
                break;
            }
            continue;
        found:
            result = list[idx];
            counts[idx]++;
            goto check;
        }

        idx = func_00472560(n);
        result = list[idx];
        counts[idx]++;
    done:
        if (tries == *(s32 *)((u8 *)arg0 + 0x2F10)) {
            break;
        }
    }
    return result;
}
