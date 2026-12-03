/* cflags: -O2 -G8 -fno-strength-reduce */
/* PAL SCES_532.85 near miss.
 * SIZE ours 88 / disc 108 in all 16 PAL placements.
 * The loop uses a retained entry pointer and count where retail reloads
 * the state count and computes the entry index again. It returns -1 on a miss.
 * The indexed table is the same one as in the exact text lookup func_0045E850.
 * Reproduce with python3 tools/check_func.py --version pal func_0045EB78
 * nonmatching/pal/game/func_0045EB78.c --diff.
 */
#include "common.h"

typedef struct {
    const char *text;
    s16 id;
    u8 pad06[10];
} TextEntry;

extern const TextEntry *D_00221484[];
typedef struct {
    s32 initialMode;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 state;
    s32 f14;
    s32 textCount;
    u32 f1C;
    s16 f20;
    s16 f22;
    s16 f24;
    u8 f26;
    u8 f27;
} TextTableState;

extern TextTableState D_0023F380[];

s32 func_0045EB78(s32 id)
{
    s32 index = 0;
    s32 result = -1;

    if (D_0023F380[0].textCount > 0) {
        const TextEntry *entries = D_00221484[0];
        if (entries[0].id == id) {
            result = 0;
        } else {
            while (++index < D_0023F380[0].textCount) {
                if (entries[index].id == id) {
                    result = index;
                    break;
                }
            }
        }
    }
    return result;
}
