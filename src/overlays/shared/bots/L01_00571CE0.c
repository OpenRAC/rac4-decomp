/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0x1C];
    f32 f1C;
    u32 f20;
    u8 pad24[4];
    u16 f28;
    u8 f2A;
    u8 pad2B[5];
} Cell;

extern Cell D_0024F120[];
extern s32 tactical_free_cells;
extern s32 tactical_used_cells;
extern vu0_q D_00242360;
extern s32 func_L01_00572020(u16, s64);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Takes a free cell for a place on the map and stores the height of the ground there. */
s32 func_L01_00571CE0(u16 *out, u32 place, f32 height) {
    vu0_q high[1], low[1];
    vu0_q *bottom;
    f32 x, y;

    if (tactical_free_cells == 0x801) {
        return 1;
    }
    *out = tactical_free_cells;
    tactical_free_cells = D_0024F120[tactical_free_cells].f28;
    D_0024F120[*out].f2A &= 0x7F;
    if (!func_L01_00572020(*out, 0)) {
        return 1;
    }
    D_0024F120[*out].f20 = place;
    x = ((place & 0x1FF) - 0.5f) * 2.0f;
    y = ((place >> 9) - 0.5f) * 2.0f;
    bottom = low;
    *bottom = high[0] = vu0_join(vu0_xy_floats(x, y), vu0_z_float_q(height));
    high[0] = vu0_add_z(high[0], vu0_const_x(0x41200000));
    *bottom = vu0_sub_z(*bottom, vu0_const_x(0x41A00000));
    if (vec_z(*bottom) <= 0.0f) {
        *bottom = vu0_set_z(*bottom, vu0_const_x(0x3C23D70A));
    }
    if (coll_test_line(high, bottom, 2, 0, 0)) {
        D_0024F120[*out].f1C = vu0_lane_z(D_00242360);
    } else {
        D_0024F120[*out].f1C = 0.0f;
    }
    D_0024F120[*out].f28 = tactical_used_cells;
    tactical_used_cells = *out;
    return 1;
}
