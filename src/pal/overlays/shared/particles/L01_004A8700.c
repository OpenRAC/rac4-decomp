/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x1C4];
    f32 f1C4;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

s32 D_L01_00221DF8 = 5;
extern s32 D_L01_00221DFC[2];
extern s32 D_L01_00221E00[2];
s32 D_L01_00221E08 = 10;
extern s32 D_L01_00221E0C[2];
extern s32 D_L01_00221E10[2];

extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 lerp_int(s32, s32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ f32 frames_50(f32 n) {
    return (n * 5.0f + 2.0f) / 6.0f;
}

static __inline__ f32 height_of(const vu0_q *v) {
    return vu0_lane_z(*v);
}

/* Dust on the ground under an object that hovers within three units of it; the closer it is, the more and the faster.
 * velocity is read before it is set, as on the disc: only its w is left, and that is set next. */
void func_L01_004A8700(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q joint;
    vu0_q ground;
    f32 strength;
    s32 count;
    s32 i;

    func_0046D258(moby, 6, &joint);
    ground = joint;
    ground = vu0_set_z(ground, vu0_load_x(vars->f1C4));
    strength = (3.0f - fabs_asm(vec_z(joint) - height_of(&ground))) / 3.0f * 0.5f;
    count = lerp_int(0, 8, strength);
    if (strength > 0.0f && strength < 1.0f) {
        for (i = 0; i < count; i++) {
            f32 heading[2];
            vu0_q position;
            vu0_q velocity;
            vu0_q drag;
            s32 rise = (func_00472E70(D_L01_00221DF8, D_L01_00221E08) * 5 + 2) / 6;
            s32 stay = (s32)(frames_50(func_00472EB8(D_L01_00221DFC[0], D_L01_00221E0C[0])) * strength) + 1;
            s32 fall = (func_00472E70(D_L01_00221E00[0], D_L01_00221E10[0]) * 5 + 2) / 6;
            vu0_q *at = &position;
            vu0_q *way = &velocity;
            vu0_q *slowing = &drag;
            vu0_q lanes;
            f32 angle;
            f32 speed;
            f32 size;
            s32 vf15;

            position = ground;
            angle = func_00472F70();
            speed = func_00475FB0(0.010000001f, 0.080000006f, strength + func_00472EB8(-0.1f, 0.1f));
            lanes = vu0_call_c60(angle, vf15);
            heading[0] = vec_x(lanes);
            heading[1] = vec_x(__builtin_prot3w(lanes));
            velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(heading[1] * speed, heading[0] * speed), vu0_pair_const_q(0, 0)));
            size = func_00475FB0(0.0f, 0.2f, strength);
            size += func_00472EB8(0.0f, 0.1f);
            velocity = vu0_set_w(velocity, vu0_w_float(size));
            drag = vu0_scale_xyz(velocity, vu0_lit_x(0.7f));
            drag = vu0_add_z(drag, vu0_float_x((rise + stay + fall) * 0.00040000002f));
            size = func_00475FB0(0.0f, 0.7f, strength);
            size += func_00472EB8(0.0f, 0.1f);
            drag = vu0_set_w(drag, vu0_w_float(size));
            func_L00_0060C1A0(at, way, slowing, 0x80505860, 0x40A0C0C0, rise, stay, fall, 0x17);
        }
    }
}
