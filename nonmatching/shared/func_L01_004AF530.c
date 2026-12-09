/*
 * SIZE ours 244 / disc 240. Inventory address calculation and scheduling around the direction store and count call differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_004AF530 nonmatching/shared/func_L01_004AF530.c --diff
 */
#include "vu0.h"

extern u8 *func_00510BE8(s32);
extern s32 func_00547EC8(u8 *, s32);
extern s16 func_00547E00(u8 *, s32);
extern void func_00547DC8(u8 *, s32, s32);
extern void func_L01_004AFBE0(vu0_q, vu0_q, s32, s32);
extern s32 func_00522868(u8 *, s32);
extern void func_004A7C50(s32);

/* Release a player's stored item, spawning it first when available. */
void func_L01_004AF530(u8 *object, s32 slot)
{
    u8 *state = *(u8 **)(object + 0xAC);
    s32 *stored = &((s32 *)(state + 0x88))[slot];
    u8 *player;
    s32 item;
    vu0_q direction;
    vu0_q position;
    s32 amount;

    if (*stored == -1)
        return;
    player = func_00510BE8(slot);
    item = *stored;
    if (func_00547EC8(*(u8 **)(player + 0x26E4), item)) {
        direction = *(vu0_q *)(*(u8 **)(player + 0x2EF0) + 0xC0);
        __asm__(
            "qmtc2 %1, $vf1\n\t"
            "vsub.xyz $vf1, $vf0, $vf1\n\t"
            "sqc2 $vf1, %0"
            : "=m"(direction) : "r"(direction) : "vf1");
        position = *(vu0_q *)(player + 0xA0);
        amount = func_00547E00(*(u8 **)(player + 0x26E4), item);
        func_L01_004AFBE0(position, direction, item, amount);
    }
    func_00547DC8(*(u8 **)(player + 0x26E4), item, 0);
    func_00522868(player, 1);
    *(s32 *)(player + 0x24B0) = 0;
    *stored = -1;
    func_004A7C50(slot);
}
