/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 area_index;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 area_contains_point(vu0_q position, s32 index);

static __inline__ s32 inside(vu0_q v, f32 x, f32 y) {
    s32 hit = 0;

    if (fabs_asm(vec_x(v)) < x && fabs_asm(vec_y(v)) < y) {
        hit = 1;
    }
    return (u8)hit;
}

static __inline__ void copy_basis(vu0_q *out, const Moby *moby) {
    vu0_q a = moby->basis[0], b = moby->basis[1], c = moby->basis[2];

    out[0] = a;
    out[1] = b;
    out[2] = c;
}

/* v in the object's own axes. */
static __inline__ vu0_q turn_back(const Moby *moby, vu0_q v) {
    vu0_q inverse[3];

    copy_basis(inverse, moby);
    vu0_transpose3(inverse, inverse);
    return vu0_turn_xyz(v, inverse);
}

/* Returns 1 when the other object is inside this one's area: the numbered area in pvars if there
   is one, else a box of half-extents 10 by 15 in this object's own axes. */
s32 trigger_contains_object(Moby *moby, Moby *other) {
    Vars *vars = moby->vars;

    if (vars->area_index >= 0) {
        if (area_contains_point(other->pos, vars->area_index)) {
            return 1;
        }
    } else {
        if (inside(turn_back(moby, vu0_sub_xyz(other->pos, moby->pos)), 10.0f, 15.0f)) {
            return 1;
        }
    }
    return 0;
}
