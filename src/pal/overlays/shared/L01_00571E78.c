#include "pal/spawn_slot.h"

typedef void (*Hook)(u8 *, s32, s32);

typedef struct Spawner {
    u8 pad0[0x50];
    SpawnSlot slots[8];
    u8 pad170[8];
    s32 f178;
} Spawner;

extern s32 func_L01_0056E200__pal(const void *, s32);
extern s32 func_0045CEC8(s32);
extern void *func_0046D428(s32, s32, s32);

/* Spawns the object of the first free slot (of 8) of a spawner and runs the object's 0xD hook. */
void func_L01_00571E78(u8 *arg0, Spawner *spawner, vu0_q arg2, SpawnRotation arg3, s32 arg4, s32 arg5)
{
    s32 i;
    s32 slot = -1;
    u8 *obj;
    Hook *h;

    for (i = 0; slot == -1 && i < 8; i++) {
        if (func_L01_0056E200__pal(spawner, i) == 0) {
            slot = i;
        }
    }
    if (slot == -1) {
        return;
    }
    obj = func_L01_0056F280(arg2, arg3, &spawner->slots[slot], (u8 *)spawner, arg0);
    if (obj == NULL || obj[0x20] == 0xFE || obj[0x20] == 0xFD) {
        return;
    }
    spawner->f178 |= 1 << slot;
    h = func_0046D428(func_0045CEC8(*(s16 *)(obj + 0xBC)), 0xD, 4);
    if (h != NULL && *h != NULL) {
        (*h)(obj, arg4, arg5);
    }
}
