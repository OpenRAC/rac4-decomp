#include "common.h"
#include "names/levels.h"

extern s32 path_wall_push_point(void *, s16, void *, void *, f32);

// Switch the +0x3D4 state to 4 when the check at +0xA0 succeeds.
void hero_push_out_of_path_walls(u8 *player) {
    u8 *data = player + 0xA0;
    if (path_wall_push_point(player, *(s16 *)(player + 0x2E18), data, data,
                          *(f32 *)(player + 0x204)) != 0) {
        *(s16 *)(player + 0x3D4) = 4;
    }
}
