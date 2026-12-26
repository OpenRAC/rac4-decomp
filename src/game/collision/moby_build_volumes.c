#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 shadow_volume_mobys[];
extern s32 D_00221444;
__asm__(".extern D_00221444, 16");
extern void shadow_shapes_build(s32 *, s32);

/* Builds the shapes of a moby's shadow in the scratchpad and returns them, or null when there are none. */
s32 *moby_build_volumes(u8 *moby) {
    s32 *shapes = (s32 *)0x70002000;

    if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0xF] == 0) {
        return 0;
    }
    shadow_volume_mobys[0] = (s32)moby;
    D_00221444 = 1;
    shadow_volume_mobys[1] = 0x1000;
    shadow_shapes_build(shapes, 0x2000);
    return *shapes ? shapes : 0;
}
