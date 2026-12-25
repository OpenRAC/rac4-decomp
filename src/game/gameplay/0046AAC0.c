#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f8;
    u8 f9;
    u8 padA[0x2];
} Type1;

typedef struct {
    Type1 f0[0x40];
    u8 f300;
    u8 pad301[0x3];
} Type2;

extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 D_1F87F0[];

/* Returns whether challenge arg1 of level arg0 can be chosen. On levels 1 and 21 only the last
   of the unfinished type-0 ones of the first eight qualifies; elsewhere it needs to be completed
   before, have type nonzero, or have the level's flag bit 3. */
s32 func_0046AAC0(s32 level, s32 index)
{
    Type1 *progress;
    s32 flags;
    s32 i;

    progress = (Type1 *)(index * 0xC + (level - 1) % 0x14 * 0x304 + (s32)D_1F87F0);
    flags = progress->f8;
    if (!(flags & 1)) {
        return 0;
    }
    if (level == 1 || level == 0x15) {
        if (index >= 8) {
            return 0;
        }
        if (!((flags >> 1) & 1) && index != 0) {
            return 0;
        }
        if (*(s32 *)((u8 *)func_0054A998(func_0054AB08(level, index)) + 0x14) != 0) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            s32 f8_i = ((Type1 *)((level - 1) % 0x14 * 0x304 + i * 0xC + (s32)D_1F87F0))->f8;
            if (((f8_i >> 1) & 1) &&
                *(s32 *)((u8 *)func_0054A998(func_0054AB08(level, i)) + 0x14) == 0 &&
                i > index) {
                return 0;
            }
        }
        return 1;
    } else {
        s32 f300 = ((Type2 *)((level - 1) % 0x14 * 0x304 + (s32)D_1F87F0))->f300;
        if ((f300 >> 3) & 1) {
            return 1;
        }
        if (*(s32 *)((u8 *)func_0054A998(func_0054AB08(level, index)) + 0x14) != 0) {
            return 1;
        }
        if (progress->f9 != 0) {
            return 0;
        }
        return 1;
    }
}
