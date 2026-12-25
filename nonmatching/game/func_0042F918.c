/* Not matching yet: BYTES 234/876 (92 words differ) (tools/try_func.py func_0042F918 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"

extern PalEffectQuad D_002212B0;
extern s32 D_0021EDD4;
extern vu0_q D_00229C80;
#define OBJECT_EFFECT_QUAD D_002212B0
#define OBJECT_EFFECT_MODE D_0021EDD4
#include "object_effect.h"

extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00472630(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern void func_00494990(vu0_q *, vu0_q *, s32);
extern void func_0047B6A8(u8 *, s32, vu0_q, f32, f32, f32, s32, s32, f32, f32, s32, f32, f32, s32, s32, s32);

static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

#define const_apart(word) __extension__({ vu0_q x_; s32 spare_; __asm__("li %0, %2" : "=r"(x_), "=r"(spare_) : "i"(word)); x_; })

static __inline__ void set_way(vu0_q *v, vu0_q way) {
    *v = vu0_set_xyz(*v, way);
}

/* Throws 25 sparks out from round the object after starting its effect, lights a flash on it and switches it to its next
 * state. velocity and flash are read before they are set, as on the disc: only their w is left. */
void func_0042F918(u8 *moby) {
    if (moby) {
        vu0_q random, place, velocity, flash, offset, lanes;
        f32 turn[2];
        s32 i, vf15;

        startObjectEffect(moby);
        offset = vu0_const_x(0x3F400000);
        for (i = 0; i < 25; i++) {
            f32 angle = heading(D_00229C80, *(vu0_q *)(moby + 0x10));

            func_00472630(1.0f, 2.0f);
            func_00472798(&random, -0.7f, 0.7f);
            place = vu0_add_xyz(*(vu0_q *)(moby + 0x10), random);
            place = vu0_add_z(place, offset);
            lanes = vu0_call_c60(func_00453B10(angle, func_00472630(0.0f, -1.5707964f)), vf15);
            turn[0] = vec_x(lanes);
            turn[1] = vec_x(__builtin_prot3w(lanes));
            set_way(&velocity, vu0_join(vu0_quad_floats(turn[1] * 0.06666667f, turn[0] * 0.06666667f), vu0_pair_const(0, 0)));
            velocity = vu0_set_z(velocity, const_apart(0x3D99999A));
            func_00494990(&place, &velocity, 225);
        }
        flash = vu0_set_x(flash, vu0_const_x(0));
        flash = vu0_set_y(flash, vu0_const_x(0));
        flash = vu0_set_z(flash, vu0_const_x(0x3DAAAAAB));
        func_0047B6A8(moby, 0xFF, flash, -1.0f, 1.0f, 2.0f, 1, 30, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 300, 1, 0);
        finishObjectEffect(moby);
    }
}
