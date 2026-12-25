/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0;
    u8 pad1;
    u8 f2;
    u8 pad3[9];
    f32 fC;
} Clip;

typedef struct {
    u8 pad0[0x18];
    Clip **f18;
} Sequence;

typedef struct {
    u8 pad0[0x48];
    Sequence *f48[1];
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[0x48 - 0x28];
    f32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 f55;
    u8 pad56[0xBC - 0x56];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32_;
    u8 pad33[0x5C - 0x33];
    Moby *f5C;
    u8 pad60[0x78 - 0x60];
    f32 f78;
    u8 pad7C[0xCC - 0x7C];
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    u8 padE0[4];
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    s32 fF0;
    s32 fF4;
    f32 fF8;
    u8 padFC[0x120 - 0xFC];
    vu0_q f120;
} Motion;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    u8 f10;
    u8 pad11[3];
    u8 f14;
    u8 pad15[0x28 - 0x15];
    f32 f28;
    f32 f2C;
    s32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[0x50 - 0x3C];
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    u16 f60;
} Jump;

extern Jump *func_00476F40(Moby *);
extern Motion *func_00476ED0(Moby *);
extern f32 func_0046C940(Moby *);
extern f32 func_00489510(Moby *);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 moby_motion_collide(Moby *, Motion *, s32);
extern void func_004767E0(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void moby_motion_find_ground(Moby *, Motion *, vu0_q *, f32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454208(f32, f32);

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xyz(vu0_square(v), vu0_ones());

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q square_xy(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return saved[0];
}

static __inline__ f32 heading(vu0_q v) {
    return func_00454328(func_00454208(vec_x(v), vec_y(v)), 3.1415927f);
}

/* Whether the moby has come down to the ground below it. */
static __inline__ s32 touches(Moby *moby, Motion *motion) {
    return vu0_lane_z(moby->f10) <= motion->fE4;
}

static __inline__ s32 above(Moby *moby, Motion *motion) {
    return vec_z(moby->f10) - motion->f78 > motion->fE4;
}

/* Slows the motion along the ground and stops it upwards. */
static __inline__ void slow(Motion *motion, Jump *jump) {
    f32 speed;

    vu0_store_x(&speed, length_xy(motion->f120));
    func_00476080(&speed, 0.0f, jump->f2C);
    motion->f120 = vu0_resize_xy(&motion->f120, speed);
    motion->f120 = vu0_set_z(motion->f120, vu0_const_x(0));
}

static __inline__ void put_down(Moby *moby, Motion *motion) {
    moby->f10 = vu0_set_z(moby->f10, vu0_load_x(motion->fE4));
}

static __inline__ void put_on_ground(Moby *moby, Motion *motion) {
    moby->f10 = vu0_set_z(moby->f10, vu0_float_x(motion->fE4));
}

static __inline__ void move_by(Moby *moby, vu0_q step) {
    moby->f10 = vu0_add_xyz(moby->f10, step);
}

static __inline__ s32 outside(vu0_q v, f32 floor) {
    s32 out = 0;

    if (vec_z(v) < floor || vec_x(v) < 2.0f || vec_x(v) > 1021.0f || vec_y(v) < 2.0f || vec_y(v) > 1021.0f || vec_z(v) < 2.0f
        || vec_z(v) > 1021.0f) {
        out = 1;
    }
    return out;
}

static __inline__ s32 has(Jump *jump, s32 flag) {
    return jump->f0 & flag;
}

/* Moves a jumping moby by one tick (gravity, turning, ground, animation rate) and returns bits
   saying why the jump ended: 1 destroy, 2 ended, 4 touched down or was pushed. */
s32 moby_step_jump(Moby *moby) {
    Jump *reaction;
    Motion *motion;
    Clip *clip;
    s32 result = 0;
    f32 time;
    f32 rate;
    f32 speed;
    f32 amount;
    f32 left;
    f32 limit;
    vu0_q step;

    reaction = func_00476F40(moby);
    if (!reaction) {
        return 2;
    }
    motion = func_00476ED0(moby);
    if (!motion) {
        return 2;
    }
    clip = *moby->f24->f48[moby->f54]->f18;
    time = func_0046C940(moby);
    if (motion->f32_ >= 5) {
        if (reaction->f60) {
            return 3;
        }
        if (!clip) {
            return 3;
        }
        if (clip->f0 < 5) {
            return 3;
        }
    }
    if (func_00489510(moby) == 0.0f) {
        moby->f48 = 0.0f;
        if (motion->f5C) {
            motion->f5C->f48 = 0.0f;
        }
        return 2;
    }
    if ((motion->f30 || motion->f32_ >= 5) && motion->f32_ >= 3) {
        f32 pull = reaction->f14 == 0 ? reaction->f34 : reaction->f38;

        motion->f120 = vu0_sub_z(motion->f120, vu0_float_x(pull));
    }
    vu0_store_here(speed, length_xy(motion->f120));
    amount = 0.020000001f;
    limit = reaction->f58;
    if (reaction->f14 >= 2) {
        amount = 0.0f;
    }
    func_00476080(&speed, amount, limit);
    motion->f120 = vu0_resize_xy(&motion->f120, speed);
    if (moby_motion_collide(moby, motion, 1)) {
        result = 4;
        motion->f120 = vu0_min_z(motion->f120, vu0_float_x(clip->fC * 0.020000001f));
    }
    move_by(moby, motion->f120);
    if (motion->f32_ >= 3) {
        f32 yaw;

        if (vu0_read_x(square_xy(motion->f120)) > 0.00040000005f) {
            yaw = heading(motion->f120);
        } else {
            yaw = motion->fD4;
        }
        func_004767E0(&motion->fD0, yaw, &motion->fD8, 0.020106195f, 0.020106195f, 12.566371f, 0);
        func_004767E0(&motion->fD4, yaw, &motion->fDC, 0.020106195f, 0.020106195f, 12.566371f, 0);
    }
    moby_motion_find_ground(moby, motion, &moby->f10, 0.0f);
    rate = moby->f48;
    if (reaction->f50 >= 0.0f) {
        switch (reaction->f14) {
        case 0:
            amount = fabsf(vu0_lane_z(motion->f120) / reaction->f34);
            if (amount > 2.0f) {
                left = (reaction->f50 - time) * 2.0f;
                rate = left / amount;
            } else {
                rate = 1.0f;
            }
            if (vu0_lane_z(motion->f120) < 0.0f) {
                reaction->f14 = 1;
            }
            break;
        case 1:
            if (reaction->f54 <= time) {
                rate = 0.0f;
            } else {
                f32 first, second;
                f32 half = reaction->f38 * -0.5f;
                s32 roots = quadratic_solve(&first, &second, half, vu0_lane_z(motion->f120) - half, vu0_lane_z(moby->f10) - motion->fE4);

                amount = 60.0f;
                if (roots > 0 && first > 0.0f && first < amount) {
                    amount = first;
                }
                amount = amount < 0.0001f ? 0.0001f : amount;
                left = (reaction->f54 - time) * 2.0f;
                rate = left / amount;
                rate = rate > 2.0f ? 2.0f : rate;
                rate = rate < 0.0f ? 0.0f : rate;
            }
            if (motion->fE4 > 0.0f && (u8)touches(moby, motion)) {
                reaction->f14 = 2;
                result |= 4;
                put_down(moby, motion);
                motion->fCC = vec_z(motion->f120) * 1.5f;
                slow(motion, reaction);
            }
            if (vu0_lane_z(motion->f120) < -0.6f) {
                result |= 2;
            }
            break;
        case 2:
            rate = 1.0f;
            if ((u8)above(moby, motion)) {
                result |= 2;
            } else {
                put_on_ground(moby, motion);
                vu0_store_x(&motion->fCC, length_xyz(motion->f120));
                slow(motion, reaction);
            }
            if ((moby->f55 & 2) || (clip && clip->f2 && clip->f2 <= time)) {
                result |= 2;
            }
            break;
        }
    } else {
        if (motion->fE4 > 0.0f && (u8)touches(moby, motion)) {
            reaction->f14 = 2;
            result |= 4;
            put_down(moby, motion);
            motion->fCC = vec_z(motion->f120) * 1.5f;
            slow(motion, reaction);
        }
        if ((moby->f55 & 2) || (clip && clip->f2 && clip->f2 <= time)) {
            result |= 2;
        }
    }
    rate = rate > 10.0f ? 10.0f : rate;
    rate = rate < 0.0f ? 0.0f : rate;
    func_00476080(&moby->f48, rate, 0.24000001f);
    if (outside(moby->f10, reaction->f28)) {
        result |= 3;
    }
    step = motion->f120;
    if (has(reaction, 2) && (result & 4) && vec_z(step) <= 0.0f) {
        result |= 2;
    }
    if ((result & 2) && (has(reaction, 1) || has(reaction, 2))) {
        result |= 1;
    }
    if (motion->fE8 >= 0 && ((reaction->f30 >> motion->fE8) & 1) && motion->fF8 > 0.0f && moby->fBC != 0x268B) {
        result |= 3;
    }
    if (vu0_read_x(length_xy(step)) < 0.022000002f) {
        reaction->f10++;
        if (reaction->f10 >= 50) {
            reaction->f10 = 50;
            if (reaction->f0 & 1) {
                result |= 3;
            } else {
                result |= 2;
            }
        }
    } else {
        reaction->f10 = 0;
    }
    motion->fF0 = 0;
    motion->fF4++;
    return result;
}
