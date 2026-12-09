/* SIZE ours 224 / disc 236. Bank addressing, state-store order, and transfer argument setup differ. Not part of the build.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00489278 nonmatching/game/func_00489278.c --diff
 */
#include "common.h"

typedef struct {
    s32 offset;
    s32 other;
} Type2;

typedef struct {
    u8 pad0[0xD81C];
    s32 start;
    Type2 entries[1];
} Type1;

typedef struct {
    u8 pad0[0xBC];
    s32 fBC;
    s16 fC0, fC2, fC4, fC6;
    u8 padC8[4];
    s16 fCC;
    s32 fD0, fD4;
} Type3;

extern Type1 D_001C2040[];
extern Type3 D_00206948[];
extern void func_00489D30(s32, s64);
extern void func_00159258(s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s64);

/* Start the requested transfer when its shared slot is idle and the entry exists. */
s32 func_00489278(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8 *transfer = (u8 *)D_00206948;
    if (*(s32 *)(transfer + 0xBC) == 0) {
        Type1 *bank = D_001C2040;
        s32 offset = bank->entries[arg1].offset;

        if (offset != 0) {
            *(s16 *)(transfer + 0xC4) = arg2;
            *(s32 *)(transfer + 0xD0) = 10;
            *(s32 *)(transfer + 0xD4) = 0xBB80;
            *(s32 *)(transfer + 0xBC) = -1;
            *(s16 *)(transfer + 0xC0) = arg0;
            *(s16 *)(transfer + 0xCC) = 1;
            *(s16 *)(transfer + 0xC6) = 1;
            *(s16 *)(transfer + 0xC2) = arg3;
            func_00159258(offset + bank->start, 0, 0, 0, (s16)arg3, 0,
                          1, 0, 0, 32, (s32)func_00489D30, (s64)(u32)(transfer + 0xBC));
            return 1;
        }
    }
    return 0;
}
