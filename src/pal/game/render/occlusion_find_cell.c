/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_0027A0F8 (src/game/0027A0F8.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 *occlusion_grid;

/* Looks up the cell x, y, z in a sparse three-level grid (by z, then y, then x) and returns the
   128-byte visibility mask stored for it, or 0 when the grid has none there. */
u8 *occlusion_find_cell(s32 x, s32 y, s32 z)
{
    u8 *base = occlusion_grid;
    u8 *data = base + *(s32 *)base;
    u16 *node = (u16 *)(base + 4);
    s32 z_index;
    s32 y_index;
    s32 x_index;

    z_index = z - node[0];
    if (z_index < 0) {
        return 0;
    }
    if (!(z_index < node[1])) {
        return 0;
    }
    if (!node[z_index + 2]) {
        return 0;
    }
    node = (u16 *)(base + node[z_index + 2] * 4);
    y_index = y - node[0];
    if (y_index < 0) {
        return 0;
    }
    if (!(y_index < node[1])) {
        return 0;
    }
    if (!node[y_index + 2]) {
        return 0;
    }
    node = (u16 *)(base + node[y_index + 2] * 4);
    x_index = x - node[0];
    if (x_index < 0 || !(x_index < node[1])) {
        return 0;
    }
    if (node[x_index + 2] == 0xFFFF) {
        return 0;
    }
    return data + node[x_index + 2] * 128;
}
