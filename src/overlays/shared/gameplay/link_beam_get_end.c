#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void link_beam_get_start(void *arg0, u128 *arg1);
extern u128 func_L00_005E99B0(u128 a0, u128 a1, f32 a2);
extern s32 level_cuboids_short;

/* Writes the end of the beam: a point between its start and a cuboid by the beam's progress,
   which it also remembers; without a cuboid it returns the remembered point. */
void link_beam_get_end(u8 *moby, u128 *out) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *cuboid;
    u128 cuboid_position;
    u128 start;
    u128 end;

    if (*(s32 *)(vars + 0x84) < 0) {
        *out = *(u128 *)(vars + 0xD0);
        return;
    }
    cuboid = (u8 *)((*(s32 *)(vars + 0x84) << 7) + level_cuboids_short);
    cuboid_position = *(u128 *)(cuboid + 0x30);
    link_beam_get_start(moby, &start);
    end = func_L00_005E99B0(start, cuboid_position, *(f32 *)(vars + 0x90));
    *out = end;
    *(u128 *)(vars + 0xD0) = end;
}
