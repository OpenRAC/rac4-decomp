/* Not matching yet: BYTES 405/584 (130 words differ) (tools/try_func.py func_L01_004D5170 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u32 flags;
    u8 pad4[0x150 - 4];
    vu0_q velocity;
} Target;

typedef struct {
    u8 pad0[0x300];
    f32 yaw;
    f32 pitch;
    f32 lead;
    u8 pad30C[4];
    void *target;
    u8 pad314[0xC];
    s32 limited;
} Vars;

extern s32 D_00220620;
extern s32 D_00220628;
f32 D_002220B0 = 0.0f;
f32 D_002220B4 = 0.0f;
extern void func_0046C978(void *, s32, vu0_q *);
extern Target *func_005112C8(void *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);

static __inline__ f32 length3(vu0_q square, vu0_q ones) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(square, ones), saved));
}

static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ Target *usable(Target *t) {
    if (t && !((t->flags & D_00220628) >> D_00220620)) {
        return t;
    }
    return 0;
}

/* Aims a turret at where its target will be when the shot reaches it. */
void func_L01_004D5170(u8 *moby, Vars *vars) {
    vu0_q saved[3];
    vu0_q p[2];
    vu0_q spot;
    Target *t;

    {
        vu0_q raw = *(vu0_q *)vars->target;

        p[1] = raw;
    p[1] = vu0_set_w(vu0_scale_xyz(raw, vu0_scalar(0x3A800000)), vu0_w_bits(0));
    }
    func_0046C978(moby, 2, &p[0]);
    spot = p[1];
    t = usable(func_005112C8(vars->target));
    if (t) {
        vu0_q ones = vu0_ones();
        vu0_q delta = vu0_sub_xyz(spot, p[0]);
        vu0_q square = vu0_square(delta);
        vu0_q sum = vu0_sum_slot_xyz(square, ones, &saved[0]);
        f32 speed = 23.0f;
        f32 distance;
        f32 time;

        saved[0] = sum;
        if (vu0_read_x(sum) < 4.0f) {
            speed = 15.0f;
        }
        speed += speed * vars->lead;
        distance = vu0_read_x(vu0_sqrt(vu0_sum_slot_xyz(square, ones, &saved[1]), &saved[1]));
        time = distance / (speed * 0.016666668f);
        p[1] = vu0_add_xyz(p[1], vu0_scale_xyz(vu0_scale_xyz(t->velocity, vu0_float_x(time)), vu0_float_x(1.0f)));
        spot = p[1];
    }
    {
        vu0_q raw = vu0_sub_xyz(spot, p[0]);
        vu0_q way = vu0_from_quad(raw);
        f32 angle = func_004539F0(vec_x(raw), vec_y(raw));
        f32 offset = 0.0f;

        if (*(s16 *)(moby + 0xBC) == 0x1A63) {
            offset = 1.5707964f;
        }
        vars->yaw = func_00453B10(angle, offset);
        vars->pitch = -func_004539F0(vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(way)), saved)), vec_z(raw));
    }
    if (vars->limited) {
        vars->pitch = fmax_asm(fmin_asm(vars->pitch, D_002220B4), D_002220B0);
    }
}
