#include "common.h"
#include "names/resident_data.h"

extern s32 func_0046AAC0(s32 arg0, s32 arg1);
extern void *func_0054A998(s32 arg0);
extern s32 func_0054AA58(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern u8 level_progress[];

/* Counts the challenges of level arg0 whose descriptor word at 0x14 is 1, that func_0046AAC0
   accepts and whose saved record has byte 9 set (probably completed). */
s32 func_004C0CD0(s32 level)
{
    s32 i = 0;
    s32 count = 0;
    s32 challenge_count = func_0054AA58(func_0054AAD8(level));

    for (; i < challenge_count; i++) {
        if (*(s32 *)((char *)func_0054A998(func_0054AB08(level, i)) + 0x14) == 1) {
            if (func_0046AAC0(level, i)) {
                if (level_progress[((level - 1) % 20) * 0x304 + i * 12 + 9]) {
                    count++;
                }
            }
        }
    }
    return count;
}
