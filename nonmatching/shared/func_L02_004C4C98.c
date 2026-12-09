/*
 * SIZE ours 228 / disc 236. The return path, spawn table indexing and branch delay slots differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L02_004C4C98 nonmatching/shared/func_L02_004C4C98.c --diff
 */
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q axes[4];
    u8 *object;
    u8 pad54[0x41C];
} Spawn;

extern Spawn D_0022CE00[];
extern void func_L01_00520A98(s32, vu0_q, vu0_q *, s32, s32, s32);

/* Record an eligible spawn slot and the player's transform relative to the object. */
s32 func_L02_004C4C98(u8 *object, u8 *state)
{
    u8 *owner = *(u8 **)(state + 0x170);
    u8 *player = *(u8 **)(owner + 0x2B8);
    s32 slot;
    s32 kind;
    Spawn *spawn;
    vu0_q *transform;

    if (player == NULL)
        return 1;
    if (player[0x266D] == 0)
        return 0;

    slot = (*(s32 (**)(u8 *))(*(u8 **)(player + 0x14) + 0x4C))(player);
    kind = *(s16 *)(D_0022CE00[slot].object + 0x86);
    if (kind != 5 && kind != 23 && kind != 19) {
        state[0x1CD] = slot;
        spawn = &D_0022CE00[(u8)slot];
        func_L01_00520A98((u8)slot, spawn->position, spawn->axes, 3, 30, 0);

        transform = *(vu0_q **)(player + 0x2EFC);
        __asm__(
            "lqc2 $vf2, %1\n\t"
            "lqc2 $vf1, %2\n\t"
            "vsub.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "=m"(*(vu0_q *)(state + 0x190))
            : "m"(*(vu0_q *)(object + 0x10)), "m"(transform[0])
            : "vf1", "vf2");
        *(vu0_q *)(state + 0x1A0) = (*(vu0_q **)(player + 0x2EFC))[1];
    }
    return 0;
}
