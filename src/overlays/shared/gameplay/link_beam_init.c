/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005DD000(s32, s32);
extern void func_L00_005EB1D8(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_set_interact_record(void *, s32, s32, s32, s32);
extern u8 *D_00222BF4[];

/* Sets up the beam: hides its path entry, spawns one segment moby of class 0x1A7B for each
   piece, clears the attachment and goes to state 1. */
void link_beam_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *entry;
    s32 *point_count;
    s32 i;
    u8 *segment;
    u128 position;

    entry = D_00222BF4[0] + (*(s32 *)(vars + 0x64) << 5);
    *(u8 **)(vars + 0x70) = entry;
    *(s32 *)(entry + 0x18) = 1;
    point_count = *(s32 **)(*(u8 **)(vars + 0x70) + 0x10);
    for (i = 0; i < *point_count - 1; i++) {
        segment = func_L00_005DD000(0x1A7B, 0);
        if (segment != 0) {
            segment[0x31] = 1;
            *(u16 *)(segment + 0x32) = 0x40;
            segment[0x30] = 0;
            *(u16 *)(segment + 0x34) |= 0x104;
            func_L00_005EB1D8(segment);
        }
        ((u8 **)(vars + 0x98))[i] = segment;
    }
    *(s32 *)(vars + 0x90) = 0;
    *(s32 *)(vars + 0x84) = -1;
    *(s32 *)(vars + 0x88) = 0;
    *(s32 *)(vars + 0x8C) = 0;
    position = *(u128 *)(moby + 0x10);
    *(u128 *)(vars + 0xD0) = 0;
    *(u128 *)(vars + 0xC0) = 0;
    *(u128 *)(vars + 0xE0) = position;
    moby_set_interact_record(moby, 6, 1, 1, 0);
    moby_set_state_level(moby, 1, -1);
}
