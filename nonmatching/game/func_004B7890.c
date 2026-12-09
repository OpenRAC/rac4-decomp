/* BYTES 9/212 (5 words differ). Register allocation and scheduling differ when writing the player's setting. Not part of the build.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004B7890 nonmatching/game/func_004B7890.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 f2F10;
} Type1;

extern s32 func_00505B20(void);
extern Type1 *func_00510BE8(s32);
extern void func_00497980(s32);
extern void func_004B5BE0(s32);
typedef struct {
    u8 pad0[0x78];
    s32 f78;
} Type2;

extern s32 D_001711D0[], D_00171EF0[][10];
extern u8 D_00171D38[];

/* Cycle the current slot's setting and apply it to the active player. */
void func_004B7890(void)
{
    s32 player = func_00505B20();
    s32 slot = func_00510BE8(player)->f2F10;
    s32 group = D_001711D0[slot];
    s32 *setting = (s32 *)((u8 *)D_00171EF0 + (group * 40 + slot * 4));

    if (*setting == 64) {
        *setting = 0;
    } else {
        *setting += 8;
        if (*setting > 64)
            *setting = 64;
    }
    {
        s32 groupOffset = group * 16;
        s32 playerOffset = player * 4;
        s32 current = D_00171EF0[group][slot];
        Type2 *target = (Type2 *)(D_00171D38 + (playerOffset + groupOffset));
        target->f78 = current;
    }
    func_00497980(16);
    func_004B5BE0(player);
}
