/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005DD000(s32, s32);
extern void func_L00_005EB1D8(void *);
extern void beam_link_stretch_parts(void *);
extern void func_L00_005E77D0(void *, s32, s32);
extern void moby_set_interact_record(void *, s32, s32, s32, s32);
extern u8 *level_rail_records_l41[];

/* Sets up a chain of linked parts along a path: marks the path record used, spawns one hidden
   class 0x1A7B part per segment and stretches them. */
void beam_link_init_l41(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *path;
    s32 *count;
    s32 i;
    u8 *part;

    path = level_rail_records_l41[0] + (*(s32 *)(vars + 0x64) << 5);
    *(u8 **)(vars + 0x6C) = path;
    *(s32 *)(path + 0x18) = 1;
    count = *(s32 **)(*(u8 **)(vars + 0x6C) + 0x10);
    for (i = 0; i < *count - 1; i++) {
        part = func_L00_005DD000(0x1A7B, 0);
        if (part != 0) {
            part[0x31] = 1;
            *(u16 *)(part + 0x32) = 0x40;
            part[0x30] = 0;
            *(u16 *)(part + 0x34) |= 0x104;
            func_L00_005EB1D8(part);
        }
        ((u8 **)(vars + 0x7C))[i] = part;
    }
    *(s32 *)(vars + 0x78) = 0;
    *(s32 *)(vars + 0x70) = 0;
    *(s32 *)(vars + 0x74) = 0;
    *(u128 *)(vars + 0xA0) = *(u128 *)(moby + 0x10);
    moby_set_interact_record(moby, 6, 1, 1, 0);
    beam_link_stretch_parts(moby);
    func_L00_005E77D0(moby, 1, -1);
}
