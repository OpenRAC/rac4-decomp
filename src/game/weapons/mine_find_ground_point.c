/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x60];
    vu0_q f60;
} MineVars;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    MineVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

s32 mine_ground_test_flags = 2;
extern vu0_q coll_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Finds where the ground is along an object's axis from a point, or gives the point itself. */
s32 mine_find_ground_point(Moby *moby, vu0_q *out, vu0_q *position) {
    vu0_q start, end;
    vu0_q direction = unit_of(((MineVars *)moby->pvars)->f60);

    end = vu0_add_xyz(*position, vu0_scale_xyz(direction, vu0_const_x(0xC1F00000)));
    start = vu0_add_xyz(*position, vu0_scale_xyz(direction, vu0_const_x(0x40000000)));
    if (coll_test_line(&start, &end, mine_ground_test_flags, moby, 0) != 0) {
        *out = coll_hit_point;
        return 1;
    }
    *out = *position;
    return 0;
}
