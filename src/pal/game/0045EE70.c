#include "common.h"

typedef struct {
    s16 field0;
    s16 field2;
    s16 count;
    s16 field6;
    s32 packedRank;
    u8 pad0C[12];
} RankEntry;

extern RankEntry D_0023F3A8;
extern char D_00222110;
extern s32 func_004FE948(char *unused, s32 index, s32 lower, s32 upper);

s32 func_0045EE70(s32 index, s16 rank)
{
    s32 i = 1;


    if (i < D_0023F3A8.count) {
        do {
            s32 next = func_004FE948(&D_00222110, index - 1, 0, 15);
            if (rank >= ((&D_0023F3A8)[next].packedRank >> 30)) {
                return index;
            }
            i++;
            index = next;
        } while (i < D_0023F3A8.count);
    }
    return index;
}
