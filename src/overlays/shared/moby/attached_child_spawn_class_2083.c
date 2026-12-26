#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E4118(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

/* Spawns a class 0x2083 moby at this one's position, stores it at vars+0x60, sets a 6.25 timer
   value and enters state 1. */
void attached_child_spawn_class_2083(u8 *moby) {
    u8 *vars;
    u8 *child;
    u8 *timer;
    u8 draw_dist;
    u16 mode_bits;

    vars = *(u8 **)(moby + 0xAC);
    child = func_L00_005DD000(0x2083, 0);
    if (child != NULL) {
        *(u128 *)(child + 0x10) = *(u128 *)(moby + 0x10);
        *(u16 *)(child + 0x32) = *(u16 *)(moby + 0x32);
        draw_dist = *(u8 *)(moby + 0x30);
        *(u8 *)(child + 0x31) = 1;
        *(u8 *)(child + 0x30) = draw_dist;
        mode_bits = *(u16 *)(child + 0x34);
        mode_bits = (mode_bits & 0xFFFC) | 0x800;
        *(u16 *)(child + 0x34) = mode_bits;
        func_L00_005E4118(child);
    }
    *(u8 **)(vars + 0x60) = child;
    timer = vars + 0x50;
    *(f32 *)(timer + 4) = 6.25f;
    *(s32 *)(timer + 8) = *(s32 *)(timer + 8) | 8;
    *(s16 *)(moby + 0x6E) = -1;
    *(u16 *)(moby + 0x36) = *(u16 *)(moby + 0x36) | 0x10;
    moby_set_state_level(moby, 1, -1);
}
