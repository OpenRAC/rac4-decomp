#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005E4118(void *);
typedef int u128 __attribute__((mode(TI)));

/* Spawns a class 0x2125 moby that copies the draw, lighting and placement fields of the given
   one and points back to it; returns it or null. */
u8 *moby_2125_spawn_copy(u8 *source) {
    u8 *spawned;
    u128 angles;
    u16 a1;
    u16 a2;

    spawned = func_L00_005DD000(0x2125, 0);
    if (spawned != NULL) {
        *(u8 *)(spawned + 0x30) = *(u8 *)(source + 0x30);
        a2 = *(u16 *)(spawned + 0x74) | 7;
        a1 = *(u16 *)(spawned + 0x34) | 0x104;
        *(u16 *)(spawned + 0x32) = *(u16 *)(source + 0x32);
        *(u8 *)(spawned + 0x31) = *(u8 *)(source + 0x31);
        *(s64 *)(spawned + 0x38) = *(s64 *)(source + 0x38);
        *(u128 *)(spawned + 0x10) = *(u128 *)(source + 0x10);
        angles = *(u128 *)(source + 0xF0);
        *(u32 *)(spawned + 0xB8) = (u32)source;
        *(u128 *)(spawned + 0xF0) = angles;
        *(u16 *)(spawned + 0x74) = a2;
        *(u16 *)(spawned + 0x34) = a1;
        func_L00_005E4118(spawned);
    }
    return spawned;
}
