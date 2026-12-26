#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005E4118(void *);

/* Spawns object 0x2087 as a child of the moby, copying its draw settings, color, position and
   rotation, and returns it or 0. */
u8 *moby_spawn_child_2087(u8 *owner) {
    u8 *child = func_L00_005DD000(0x2087, 0);
    if (child != NULL) {
        *(u8 *)(child + 0x30) = *(u8 *)(owner + 0x30);
        *(u16 *)(child + 0x32) = *(u16 *)(owner + 0x32);
        *(u8 *)(child + 0x31) = 1;
        *(s64 *)(child + 0x38) = *(s64 *)(owner + 0x38);
        *(u128 *)(child + 0x10) = *(u128 *)(owner + 0x10);
        *(u128 *)(child + 0xF0) = *(u128 *)(owner + 0xF0);
        *(u32 *)(child + 0xB8) = (u32)owner;
        func_L00_005E4118(child);
    }
    return child;
}
