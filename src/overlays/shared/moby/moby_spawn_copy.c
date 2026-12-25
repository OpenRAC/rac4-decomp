#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005E4118(void *);

// Spawn a copy of the object scaled by its class size; return it or 0.
u8 *moby_spawn_copy(u8 *source, s32 object_class, s32 arg2) {
    u8 *copy = func_L00_005DD000(object_class, 0x80);

    if (copy != 0) {
        u16 id = *(u16 *)(source + 0x32);
        copy[0x31] = 1;
        *(u16 *)(copy + 0x32) = id;
        *(f32 *)(copy + 0x70) = *(f32 *)(copy + 0x70) *
            (*(f32 *)(source + 0x70) / *(f32 *)(*(u8 **)(source + 0x24) + 0x24));
        *(u128 *)(copy + 0x10) = *(u128 *)(source + 0x10);
        *(u128 *)(copy + 0xF0) = *(u128 *)(source + 0xF0);
        *(s64 *)(copy + 0x38) = *(s64 *)(source + 0x38);
        copy[0x30] = arg2;
        *(s16 *)(copy + 0x34) = 0;
        func_L00_005E4118(copy);
        return copy;
    }
    return 0;
}
