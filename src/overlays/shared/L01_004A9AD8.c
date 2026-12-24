/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xF8];
    f32 heading;
} Leader;

typedef struct {
    u8 pad0[0x672];
    u8 mirrored;
    u8 pad673[0x4D];
    Leader *leader;
    u8 pad6C4[0x4C];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern f32 func_00453B10(f32, f32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, f32, f32, s32);
extern s32 func_00445488(void);

/* Finds a place six units away from an object, one of the four directions a quarter turn apart, that is free and has
 * ground under it; without one it is the target stored before. The place is read before it is set, as on the disc: only its w is left. */
vu0_q func_L01_004A9AD8(Moby *moby) {
    Vars *vars = moby->vars;
    f32 angle = func_00453B10(vars->leader->heading, vars->mirrored ? 0.0f : 0.7853980f);
    f32 pair[2];
    vu0_q place;
    vu0_q start;
    vu0_q *to = &place;
    s32 vf15;
    s32 i;

    start = moby->position;
    start = vu0_add_z(start, vu0_const_x(0x3F800000));
    for (i = 0; i < 4; i++) {
        angle = func_00453B10(angle, vars->mirrored ? -1.5707964f : 1.5707964f);
        vu0_sin_cos(angle, pair, vf15);
        place = vu0_set_xyz(place, vu0_from_quad(pcpyld_asm(vu0_pair_const_q(0, 0), vu0_quad_floats(pair[1] * 6.0f, pair[0] * 6.0f))));
        place = vu0_set_z(place, vu0_const_x(0x3F800000));
        place = vu0_add_xyz(place, start);
        if (func_00441088(&start, to, 2, 0, 0) == 0) {
            f32 ground = func_00473FE8(place, 2, 1.0f, 32.0f, 0);

            if (ground > 0.0f && func_00445488() < 0) {
                place = vu0_set_z(place, vu0_float_x(ground));
                return place;
            }
        }
    }
    return vars->target;
}
