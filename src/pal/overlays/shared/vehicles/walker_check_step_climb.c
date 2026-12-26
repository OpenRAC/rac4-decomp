/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*velocity)(s32);
} Kind;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    s32 parent;
    u8 padBC[4];
    vu0_q rows[3];
} Moby;

typedef struct {
    u8 pad000[0x38];
    u8 thrown;
    s8 side;
    u8 pad03A[0x41 - 0x3A];
    u8 stuck;
    u8 pad042[0x4C - 0x42];
    Kind *kind;
    u8 pad050[0xC8 - 0x50];
    s16 surfaces[4];
    u8 pad0D0[0x270 - 0xD0];
    vu0_q points[4];
    u8 hit[4];
    f32 height[4];
    s8 used[4];
} Vars;

/* The two feet of each side, and each side's direction in the moby's own axes. */
extern s32 walker_step_leg_pairs[4][2];
extern vu0_q D_L01_003ABAD0[4];
extern vu0_q D_L01_00222630;
extern f32 collision_sweep_sphere(f32, vu0_q, vu0_q, s32, void *);
extern s32 walker_surface_is_safe(s32);
extern void walker_jump(Moby *, Vars *, f32);
vu0_q *D_L01_00222608 = D_L01_003ABAD0;

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* How much of the whole a part is, from 0 to 1. */
static __inline__ f32 fraction(f32 part, f32 whole) {
    return larger(0.0f, smaller(1.0f, part / whole));
}

/* A point moved to a height. */
static __inline__ vu0_q at_height(vu0_q v, f32 height) {
    return vu0_set_z(v, vu0_float_x(height));
}

/* The point 0.85 above a place, along a moby's own up. */
static __inline__ vu0_q above(vu0_q place, const vu0_q *rows) {
    return vu0_add_xyz(place, vu0_scale_xyz(rows[2], vu0_lit_x(0.85f)));
}

/* A direction turned by a moby's axes. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *rows) {
    s32 acc;

    return vu0_turn4_row(v, rows[0], rows[1], rows[2], vu0_unit_r(), acc);
}

/* Throws the moby up onto a ledge: a side whose two feet stand on one level
 * while the two opposite feet hang free. If something is in the way there,
 * the moby is pushed back from that side, more with each frame. */
void walker_check_step_climb(Moby *moby, Vars *vars) {
    vu0_q way;
    vu0_q *velocity = vars->kind->velocity(moby->parent);
    s32 found;
    s32 i, j, slot;

    if (moby->state != 3 || vu0_lane_z(*velocity) < 0.020000001f) {
        found = -1;
        for (i = 0; i < 4; i++) {
            f32 ground = 0.0f, foot = 0.0f, high = 0.0f, low = 1024.0f, other;
            vu0_q from, to, sum, half, reach;
            const vu0_q *none;
            s32 opposite;

            for (j = 0; j < 2 && vars->hit[slot = walker_step_leg_pairs[i][j]] != 0 && walker_surface_is_safe(vars->surfaces[slot]) != 0; j++) {
                foot += vu0_lane_z(*(vars->points + slot));
                ground += vars->height[slot];
                low = smaller(vars->height[slot], low);
                high = larger(vars->height[slot], high);
            }
            if (j != 2) {
                continue;
            }
            if (2.0f < high - low) {
                continue;
            }
            foot = vu0_lane_z(moby->position) - foot * 0.5f;
            if (1.0f < foot) {
                continue;
            }
            ground *= 0.5f;
            other = 0.0f;
            opposite = (i + 2) % 4;
            for (j = 0; j < 2 && vars->hit[slot = walker_step_leg_pairs[opposite][j]] == 0 && vars->used[slot] < 0; j++) {
                other += vars->height[slot];
            }
            if (j < 2) {
                continue;
            }
            other *= 0.5f;
            if (ground - other < 3.5f) {
                continue;
            }
            way = turned(D_L01_00222608[i], moby->rows);
            way = vu0_set_z(way, vu0_lit_x(0.0f));
            vu0_normalize(&way);
            from = above(moby->position, moby->rows);
            to = at_height(from, ground + 2.0f);
            if (collision_sweep_sphere(1.5f, from, to, 0x10006, NULL) < 1.0f) {
                found = i;
                continue;
            }
            none = &D_L01_00222630;
            half = vu0_lit_x(0.5f);
            reach = vu0_lit_x(4.0f);
            sum = *none;
            for (j = 0; j < 2; j++) {
                slot = walker_step_leg_pairs[i][j];
                sum = vu0_add_xyz(sum, *(vars->points + slot));
            }
            from = to;
            to = vu0_copy_z(vu0_add_xyz(vu0_scale_xyz(sum, half), vu0_scale_xyz(way, reach)), from);
            if (collision_sweep_sphere(1.5f, from, to, 0x10006, NULL) < 1.0f) {
                found = i;
                continue;
            }
            from = to;
            to = at_height(from, ground - 2.5f);
            if (collision_sweep_sphere(1.5f, from, to, 6, NULL) == 1.0f) {
                found = i;
                continue;
            }
            vars->thrown = 1;
            *velocity = vu0_scale_xyz(way, vu0_lit_x(0.24000001f));
            walker_jump(moby, vars, ground + 2.0f - vu0_lane_z(moby->position));
            vars->side = i;
            break;
        }
        if (found >= 0) {
            f32 part;

            if (vars->stuck < 25) {
                vars->stuck++;
            }
            way = turned(D_L01_00222608[found], moby->rows);
            way = vu0_set_z(way, vu0_lit_x(0.0f));
            vu0_normalize(&way);
            part = fraction(vars->stuck, 25.0f);
            way = vu0_scale_xyz(way, vu0_float_x(-(part * 0.13000001f)));
            *velocity = vu0_set_xy(*velocity, vu0_lerp_xy(*velocity, way, vu0_float_x(part * part * 0.8f)));
            return;
        }
    }
    vars->stuck = 0;
}
