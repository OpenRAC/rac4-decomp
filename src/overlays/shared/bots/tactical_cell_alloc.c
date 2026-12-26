/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1C];
    f32 height;
    u32 packed_position;
    u8 pad24[4];
    u16 next;
    u8 flags;
    u8 pad2B[5];
} TacticalCell;

extern TacticalCell tactical_cells[];
extern s32 tactical_free_cells;
extern s32 tactical_used_cells;
extern vu0_q collision_hit_point;
extern s32 tactical_cell_clear(u16, s64);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Takes a free cell for a place on the map and stores the height of the ground there. */
s32 tactical_cell_alloc(u16 *out, u32 place, f32 height) {
    vu0_q high[1], low[1];
    vu0_q *bottom;
    f32 x, y;

    if (tactical_free_cells == 0x801) {
        return 1;
    }
    *out = tactical_free_cells;
    tactical_free_cells = tactical_cells[tactical_free_cells].next;
    tactical_cells[*out].flags &= 0x7F;
    if (!tactical_cell_clear(*out, 0)) {
        return 1;
    }
    tactical_cells[*out].packed_position = place;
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
        tactical_cells[*out].height = vu0_lane_z(collision_hit_point);
    } else {
        tactical_cells[*out].height = 0.0f;
    }
    tactical_cells[*out].next = tactical_used_cells;
    tactical_used_cells = *out;
    return 1;
}
