/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_10.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x, y, z;
} Point;

extern Point explosive_barrel_puff_offsets[4];
extern s32 rand_below(s32);
extern void lightning_arc_draw_long_sparks_l10(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, f32, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Now and then starts a puff at each of the moby's four vents, two along its side and two along its up axis. */
void explosive_barrel_emit_vent_sparks_l10(Moby *moby) {
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->scale;
        vu0_q dir = m[1];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(explosive_barrel_puff_offsets[0].x, explosive_barrel_puff_offsets[0].y), vu0_load_z(explosive_barrel_puff_offsets[0].z)), vu0_float_x(size)), m), moby->position);
        lightning_arc_draw_long_sparks_l10(moby, position, dir, size * 45.0f, 0.0f, 0.0f, 0.0f, 0.1f, 1.0f, 1, 1);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->scale;
        vu0_q dir = m[1];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(explosive_barrel_puff_offsets[3].x, explosive_barrel_puff_offsets[3].y), vu0_load_z(explosive_barrel_puff_offsets[3].z)), vu0_float_x(size)), m), moby->position);
        lightning_arc_draw_long_sparks_l10(moby, position, dir, size * 45.0f, 0.0f, 0.0f, 0.0f, 0.1f, 1.0f, 1, 1);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->scale;
        vu0_q dir = m[2];
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(explosive_barrel_puff_offsets[1].x, explosive_barrel_puff_offsets[1].y), vu0_load_z(explosive_barrel_puff_offsets[1].z)), vu0_float_x(size)), m), moby->position);
        dir = vu0_add_y(dir, vu0_const_x(0xBEB33333));
        lightning_arc_draw_long_sparks_l10(moby, position, dir, size * 45.0f, 0.45f, 0.45f, 0.15f, 0.25f, 1.0f, 1, 0);
    }
    if (rand_below(15) == 0) {
        const vu0_q *m = moby->basis;
        f32 size = moby->scale;
        vu0_q position = vu0_add_xyz(vu0_turn_xyz(vu0_scale_xyz(join(vu0_load_xy(explosive_barrel_puff_offsets[2].x, explosive_barrel_puff_offsets[2].y), vu0_load_z(explosive_barrel_puff_offsets[2].z)), vu0_float_x(size)), m), moby->position);
        lightning_arc_draw_long_sparks_l10(moby, position, m[2], size * 45.0f, 0.45f, 0.45f, 0.15f, 0.25f, 1.0f, 1, 0);
    }
}
