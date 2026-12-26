/* cflags: @divpad -ffast-math -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    vu0_q rows[3];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    s32 first[4];
    s32 second[4];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Cuboid *level_cuboids;
extern vu0_q zero_vector;

/* Returns the length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q ones = vu0_ones();

    v = vu0_square(v);
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(v, ones), saved));
}


/* Fills the start and end points of a slot and grows the reach by the length of the turned diagonal. */
s32 cuboid_pair_get_endpoints_l05(Moby *moby, u32 index, vu0_q *start, vu0_q *end, f32 *reach) {
    Vars *vars = moby->vars;
    vu0_q corner;
    vu0_q xy, zw;
    Cuboid *to;
    f32 length;

    *reach = 0.0f;
    if (index >= 4 || vars->first[index] == -1 || vars->second[index] == -1) {
        *start = zero_vector;
        *end = zero_vector;
        return 0;
    }
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3F800000, 0x3F800000);
    corner = vu0_join(xy, zw);
    *start = level_cuboids[vars->first[index]].pos;
    to = &level_cuboids[vars->second[index]];
    *end = to->pos;
    corner = vu0_turn(corner, to->rows);
    length = length_of(corner);
    *reach = length > *reach ? length : *reach;
    return 1;
}
