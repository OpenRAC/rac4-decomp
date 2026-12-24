/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void turn(vu0_q *v, const vu0_q *basis) {
    *v = vu0_turn_xyz(*v, basis);
}

static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

static __inline__ void set_time(vu0_q *v, f32 time) {
    *v = vu0_set_w(*v, vu0_w_float(time));
}

static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q by) {
    *out = vu0_scale_xyz(*v, by);
}

/* Throws ten puffs of smoke below a moby, spread over a disc in its own frame. position and velocity are read before they are
 * set, as on the disc: only the w of position is left, and the w of velocity is set last. */
void func_L01_004AE0D8(Moby *moby) {
    vu0_q position;
    vu0_q velocity;
    vu0_q drag;
    vu0_q centre;
    s32 i;

    centre = pack(vu0_xy_const(0, 0), vu0_z_const(0));
    turn(&centre, moby->basis);
    centre = vu0_add_xyz(centre, moby->position);
    for (i = 0; i < 10; i++) {
        s32 first = func_00472590(1, 1);
        s32 life = func_00472590(15, 25);
        s32 fade = func_00472590(5, 8);
        f32 angle;
        s32 color;

        angle = func_00472690();
        flat_direction(&position, angle, func_004725D8(0.0f, 1.0f));
        turn(&position, moby->basis);
        position = vu0_add_xyz(position, centre);
        angle = func_00472690();
        flat_direction(&velocity, angle, func_004725D8(0.0f, 0.10000001f));
        set_height(&velocity, -func_004725D8(0.10000001f, 0.3f));
        turn(&velocity, moby->basis);
        set_time(&velocity, func_004725D8(0.0f, 0.1f) + 2.0f);
        scale(&drag, &velocity, vu0_const_x(0x40000000));
        turn(&drag, moby->basis);
        set_time(&drag, func_004725D8(0.0f, 0.1f) + 2.0f);
        color = func_00453C68(0x60606060, 0x50404040, func_004725D8(0.0f, 1.0f));
        func_L00_006093E8(&position, &velocity, &drag, color, 0x202020, first, life, fade,
                          func_00472560(6) == 0 ? 0x10017 : 0x17);
    }
}
