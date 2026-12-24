/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern f32 func_004725D8(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_001633D0(void);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

static __inline__ void add_to_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void add_to_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

/* Spawns one or two spark trails at a point; more of them and longer-lived ones for a larger strength. The velocity is
 * read before it is set, as on the disc: only its w is replaced by hand, x to z follow one by one. */
void func_L01_004A47E8(f32 *origin, f32 amount) {
    vu0_q position;
    vu0_q velocity;
    vu0_q end;
    f32 strength;
    s32 count;
    s32 i;
    s32 life;
    s32 bias;
    s32 size;
    s32 first;
    s32 colour;

    strength = amount; strength = strength < 1.0f ? strength : 1.0f;
    strength = strength > 0.0f ? strength : 0.0f;
    count = func_004725D8(0.0f, 1.0f) < strength ? 2 : 1;
    for (i = 0; i < count; i++) {
        {
            f32 x = origin[0] * (1.0f / 1024.0f);
            f32 y = origin[1] * (1.0f / 1024.0f);
            f32 z = origin[2] * (1.0f / 1024.0f);

            position = vu0_join(vu0_xy_mixed(x, y), vu0_z_float(z));
        }
        add_to_x(&position, func_004725D8(-0.2f, 0.2f));
        add_to_y(&position, func_004725D8(-0.2f, 0.2f));
        set_x(&velocity, func_004725D8(-0.0033333336f, 0.0033333336f));
        set_y(&velocity, func_004725D8(-0.0033333336f, 0.0033333336f));
        set_z(&velocity, func_004725D8(0.0033333336f, 0.020000001f));
        set_w(&velocity, func_004725D8(0.075f, 0.125f));
        end = velocity;
        {
            u64 zero = vu0_pair_const(0, 0);
            end = vu0_set_xy(end, vu0_pack(zero, zero));
        }
        set_w(&end, func_004725D8(0.3f, 0.6f));
        life = func_00472560(0x14);
        bias = (s32)(strength * 60.0f) + 0x1E;
        life += bias;
        size = func_00472560(0xA) + bias;
        first = func_001633D0();
        colour = func_00453C68(0x30202020, 0x40707070, (f32)(first * func_001633D0()));
        func_L00_006093E8(&position, &velocity, &end, colour, 0x20606060, 1, life, size, -1);
    }
}
