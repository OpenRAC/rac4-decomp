/* cflags: -Wuninitialized */
/* Not matching yet. BYTES 29/180 (11 words differ).
 * Differing instruction offsets include 0xC, 0x14, 0x18, 0x20 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_0045EE70 nonmatching/pal/game/func_0045EE70.c --diff
 */
#include "common.h"

typedef struct {
    s16 field0;
    s16 field2;
    s16 count;
    s16 field6;
    s32 packedRank;
    u8 pad0C[12];
} RankEntry;

extern s16 D_0023F3A8[];
extern char D_00222110;
extern s32 func_004FF9B8(char *unused, s32 index, s32 lower, s32 upper);

s32 func_0045EE70(s32 index, s16 rank)
{
    s32 i = 1;
    RankEntry *entries = (RankEntry *)D_0023F3A8;

    if (i < entries[0].count) {
        do {
            s32 next = func_004FF9B8(&D_00222110, index - 1, 0, 15);
            if (rank >= (entries[next].packedRank >> 30)) {
                break;
            }
            i++;
            index = next;
        } while (i < entries[0].count);
    }
    return index;
}
