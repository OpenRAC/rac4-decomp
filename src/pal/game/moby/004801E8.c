/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xBC - 0x20];
    s16 cls;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

typedef struct {
    u8 pad00[0x25CC];
    s32 f25CC;
    u8 pad25D0[4];
} PlayerPad;

typedef struct {
    u8 pad00[0x2EC];
    Moby *f2EC;
    u8 pad2F0[0x25CC - 0x2F0];
    s32 f25CC;
} Player;

typedef struct {
    s32 flags;
    s32 state;
    u16 f08;
    u8 pad0A[2];
    s32 changed;
    f32 f10;
    f32 f14;
    s32 f18;
    u8 pad1C[4];
    s16 f20;
    s16 f22;
    f32 f24;
    f32 f28;
    u8 pad2C[0x32 - 0x2C];
    u8 f32;
    u8 pad33[0x40 - 0x33];
    void *f40;
    s32 f44;
    u8 pad48[0x50 - 0x48];
    s32 f50;
    void *f54;
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    s32 f70;
    u8 pad74[4];
    f32 f78;
    f32 f7C;
    u8 pad80[0x90 - 0x80];
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;
    u8 padB4[4];
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    s32 fF0;
    s32 fF4;
    u8 padF8[0x104 - 0xF8];
    f32 f104;
    u8 pad108[0x114 - 0x108];
    f32 f114;
    u8 pad118[8];
    vu0_q f120;
    vu0_q f130;
    vu0_q f140;
    u8 pad150[0x10];
    vu0_q f160;
    u8 pad170[0x20];
    vu0_q f190;
} Mover;

typedef struct {
    vu0_q pos;
} Path;

typedef struct {
    vu0_q q;
} Vec;

extern s32 game_frame_count;
extern Player *hero_list[];
extern vu0_q D_00239880;

extern Mover *func_00476ED0(void *);
extern Path *func_00476F08(void *);
extern u8 func_00489290(s32, s32);
extern void func_00478940(void *, void *, vu0_q, void *, vu0_q *, void *);
extern f32 func_00454208(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00475FB0(f32 a, f32 b, f32 t);
extern f32 func_004767E0(f32 *pos, f32 target, f32 *vel, s32 mode, f32 step, f32 accel, f32 max_speed);
extern void func_0048F678(u8 *, u8 *);
extern void func_0048F6C0(u8 *, u8 *);
extern s32 nav_path_update(Path *, vu0_q *, vu0_q *);
extern void *func_0045D890(void *);
extern void target_list_collect(s32 *, void *, s32, s32, vu0_q *, s32, s32, f32);
extern void steering_compute_step(vu0_q *, vu0_q *, vu0_q *, void *, s32, f32, f32, s32, s32);
extern s32 func_00483D60(void *, void *);
extern s32 area_contains_point(vu0_q, s32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern s32 moby_motion_collide(void *, void *, s32);
extern void moby_motion_find_ground(void *, void *, vu0_q *, f32);

static __inline__ f32 len3sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len2sq(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 len3(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_slot_xyz(vu0_square(v), vu0_ones(), &saved[0]), saved);
    return vu0_read_x(root);
}

static __inline__ f32 len2(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* A vector scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize_down(vu0_q v, f32 length) {
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 bits;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(sum));
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    sum = vu0_sum_scheduled_xyz(product, sum);
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
    if (bits) {
        __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=&j"(r) : "j"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

static __inline__ vu0_q dot_saved(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_scheduled_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

static __inline__ s32 far2(vu0_q a, vu0_q b) {
    s32 far = 0;

    if (fabs_asm(vec_x(a) - vec_x(b)) < 0.5f && fabs_asm(vec_y(a) - vec_y(b)) < 0.5f) {
    } else {
        far = 1;
    }
    return far;
}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

static __inline__ vu0_q root3(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    v = vu0_square(v);
    v = vu0_sum_acc(v, vu0_ones(), acc);
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(saved[0]) : "j"(v));
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(v));
    saved[1] = v;
    return v;
}

static __inline__ void clear(s32 *n) {
    *n = 0;
}

static __inline__ f32 yaw(vu0_q v) {
    return func_00454208(vec_x(v), vec_y(v));
}

/* Moves a walking or flying moby toward a target for one frame: path following, turning, speed,
   gravity and ground checks. Mode 0 walks on the ground; nonzero moves in three dimensions.
   Returns 1 when it ran, 0 when the moby has no mover or is not due. */
s32 func_004801E8(Moby *moby, vu0_q target, s32 mode, f32 speed, f32 angle) {
    vu0_q delta;
    vu0_q goal;
    s32 count;
    vu0_q next;
    Vec probe;
    s32 hit;
    s32 too_high;
    Mover *mover;
    Path *path;
    f32 old_speed;
    f32 oldDC;
    f32 oldD8;
    f32 old_wanted_speed;
    f32 heading;
    f32 max_speed;
    f32 heading_error;
    f32 target_distance;
    f32 goal_distance;
    s32 i;
    s32 stuck;
    s32 leaves_area;
    s32 dir;
    s32 block;
    s32 low;
    s32 below_ground;
    s32 area_index;

    mover = func_00476ED0(moby);
    if (mover == 0) {
        return 0;
    }
    if (mover->f32 != 0) {
        return 0;
    }
    if (!(mover->f70 < game_frame_count)) {
        return 0;
    }
    if (mover->state & 0x100000) {
        return 0;
    }
    if (mover->state & 0x100) {
        return 0;
    }
    old_speed = mover->fBC;
    oldDC = mover->fDC;
    oldD8 = mover->fD8;
    old_wanted_speed = mover->fB8;

    if (mode != 0) {
        func_00489290((s32)moby, 0);
    } else if (mover->f54 != 0) {
        func_00478940(moby, mover->f54, moby->pos, &moby->fF0, &moby->pos, &moby->fF0);
    }

    if (mover->flags & 0x10000) {
        Player *p;

        for (i = 0, p = hero_list[0]; i < 10; p = hero_list[++i]) {
            Moby *o;

            if (p != 0 && p->f25CC == 0x37 && (o = p->f2EC) != 0 && o->cls == 0x2075) {
                vu0_q center = *(vu0_q *)&o->pos;

                if (len3sq(vu0_sub_xyz(target, center)) < 9.0f) {
                    target = vu0_add_xyz(center, vu0_resize_copy(vu0_sub_xyz(moby->pos, center), 3.0f));
                }
            }
        }
    }

    {
    s32 buf[32];

    mover->f160 = target;
    mover->f114 = angle;
    path = func_00476F08(moby);
    if ((mover->flags & 8) && path != 0) {
        if ((game_frame_count & 0xF) == (((s32)moby >> 8) & 0xF)) {
            vu0_q *leaves_area = &mover->f190;

            if (64.0f < len3sq(vu0_sub_xyz(*leaves_area, target))) {
                func_0048F678((u8 *)leaves_area, (u8 *)&target);
            } else {
                func_0048F6C0((u8 *)leaves_area, (u8 *)&target);
            }
        }
        if ((game_frame_count & 1) == (((s32)moby >> 8) & 1)) {
            if (nav_path_update(path, &moby->pos, &mover->f190) == 2) {
                if ((mover->f22 += 2) >= 8) {
                    mover->state |= 0x400;
                }
            } else {
                mover->f22 = 0;
                mover->state &= ~0x400;
            }
        }
        if (mover->f22 == 0) {
            vu0_q off = vu0_sub_xyz(path->pos, target);

            if (len2sq(off) < 4.0f) {
                goal = target;
            } else {
                goal = path->pos;
            }
            if (angle_distance(angle, func_00454208(vec_x(target) - vec_x(moby->pos), vec_y(target) - vec_y(moby->pos))) < 0.0174532925f) {
                angle = func_00454208(vec_x(goal) - vec_x(moby->pos), vec_y(goal) - vec_y(moby->pos));
            }
        } else {
            goal = target;
        }
        if (mover->flags & 0x80000) {
            vu0_q z = vu0_float_x(vu0_lane_z(target));

            __asm__("vminix.z %0, %0, %1x" : "+j"(goal) : "j"(z));
        }
    } else {
        goal = target;
    }

    if (mover->flags & 0x10) {
        void **r = (void **)func_0045D890(moby);

        if (mover->f40 != 0) {
            steering_compute_step(&delta, &goal, &moby->pos, mover->f40, mover->f44, 0.0f, 2.0f, mover->f58, mode);
        } else if (r != 0 && *r != 0) {
            steering_compute_step(&delta, &goal, &moby->pos, (u8 *)*r + 0x10, *(s32 *)((u8 *)*r + 0xC), 0.0f, 2.0f, mover->f58, mode);
        } else {
            clear(&count);
            target_list_collect(&count, buf, 0x20, mover->f08, &moby->pos, 0, 0, 16.0f);
            steering_compute_step(&delta, &goal, &moby->pos, buf, count, 0.0f, 2.0f, mover->f58, mode);
        }
    } else {
        delta = vu0_sub_xyz(goal, moby->pos);
        if (mode == 0) {
            delta = vu0_set_z(delta, vu0_const_x(0));
        }
    }

    }
    heading = angle;
    max_speed = speed;
    if (mode == 0) {
        max_speed = mover->fA0;
        if (((0.0f < mover->fB8 || (mover->state & 8)) && !(mover->state & 4)) || 0.0f < mover->fBC) {
            if (0.0f < mover->fBC) {
                heading = yaw(mover->f120);
            } else {
                heading = yaw(delta);
            }
        } else if (0.0f < __builtin_fabsf(mover->fD8) || 0.34906584f < angle_distance(mover->fD0, angle)) {
            heading = angle;
        } else {
            heading = mover->fD0;
        }
        heading_error = angle_distance(heading, angle);
        if (1.2217305f < heading_error && heading_error < 2.3561945f && (mover->state & 2)) {
            if (func_00454370(heading, angle) < 0.0f) {
                heading = func_00454328(heading, 1.5707964f);
            } else {
                heading = func_00454370(heading, 1.5707964f);
            }
            max_speed = mover->fA4;
        }
        if (2.3561945f <= heading_error && (mover->state & 1)) {
            heading = func_00454328(heading, 3.1415927f);
            max_speed = mover->fA8;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 turn = angle_distance(mover->fD0, heading);

        if ((mover->flags & 0x100) || mode != 0 || turn < 0.08726646f) {
            mover->state &= ~8;
        } else if (1.5707964f < turn) {
            mover->state |= 8;
        }
    }

    if (mode != 0) {
        goal_distance = len3(vu0_sub_xyz(moby->pos, goal));
    } else {
        goal_distance = len2(vu0_sub_xyz(moby->pos, goal));
    }
    if (mode != 0) {
        target_distance = len3(vu0_sub_xyz(moby->pos, target));
    } else {
        target_distance = len2(vu0_sub_xyz(moby->pos, target));
    }
    if (target_distance < mover->f90) {
        mover->state = (mover->state & ~8) | 4;
    } else {
        mover->state &= ~4;
    }
    if (goal_distance < mover->f90) {
        mover->fB8 = 0.0f;
    } else if (mover->state & 8) {
        mover->fB8 = 0.0f;
        mover->state &= ~4;
    } else if (mover->f98 <= goal_distance) {
        mover->fB8 = mode ? mover->fAC : mover->fA0;
    } else if (mover->f94 <= goal_distance) {
        f32 t = (goal_distance - mover->f94) / (mover->f98 - mover->f94);

        mover->fB8 = func_00475FB0(mover->f9C, mode ? mover->fAC : mover->fA0, t);
    } else if (mover->f90 <= goal_distance) {
        mover->fB8 = mover->f9C;
    }
    {
        f32 t = mover->fB8 > speed ? speed : mover->fB8;

        t = t > max_speed ? max_speed : t;
        mover->fB8 = t;
        if (0.0f < t) {
            mover->state &= ~4;
        }
    }

    if (moby->cls != 0x242C && moby->cls != 0x24B7) {
        f32 opposite = func_00454328(3.1415927f, mover->fD4);
        f32 a = func_00454370(mover->fD0, opposite);
        f32 b = func_00454370(heading, opposite);

        dir = 0;
        if (a * b < 0.0f) {
            dir = 1;
            if (0.0f < func_00454370(mover->fD0, mover->fD4)) {
                dir = -1;
            }
        }
        if (fabs_asm(func_004767E0(&mover->fD0, heading, &mover->fD8, dir, mover->fC0, mover->fC4, mover->fC8 * mover->f104)) < 0.0174532925f && mover->fD8 < mover->fC4) {
            mover->fD0 = heading;
            mover->fD8 = 0.0f;
        }
        if (fabs_asm(func_004767E0(&mover->fD4, angle, &mover->fDC, 0, mover->fC0, mover->fC4, mover->fC8 * mover->f104)) < 0.0174532925f && mover->fDC < mover->fC4) {
            mover->fD4 = angle;
            mover->fDC = 0.0f;
        }
    }

    if (mover->fF0 != 0 || mode != 0) {
        vu0_q accel;
        vu0_q clamped;
        f32 len = len3(delta);

        if (0.0f < len) {
            f32 k = mover->fB8 * mover->f104 / len;

            delta = vu0_scale_xyz(delta, vu0_float_x(k));
        }
        accel = vu0_copy(vu0_sub_xyz(delta, mover->f120));
        clamped = vu0_copy(accel);
        len = len3(clamped);
        if (mover->fB0 < len) {
            f32 k = mover->fB0 / len;

            clamped = vu0_scale_xyz(vu0_copy(accel), vu0_float_x(k));
        }
        if (mode == 0 && mover->fE0 > mover->f28) {
            vu0_q n;
            vu0_q down = vu0_pack(vu0_xy_zero(), vu0_zw_const(0xBF800000));
            f32 nz;

            {
                vu0_q *unit = &n;

                n = mover->f140;
                vu0_normalize(unit);
            }
            nz = vec_z(n);
            nz = nz * nz;
            down = vu0_sub_xyz(down, vu0_scale_xyz(n, dot_saved(down, n)));
            {
                f32 g = mover->f24 * 0.00040000002f;
                f32 t = mover->f7C - g * (1.0f - nz);

                mover->f7C = t < mover->fA0 ? mover->fA0 : t;
            }
            clamped = vu0_add_xyz(clamped, resize_down(down, mover->f7C));
        }
        mover->f120 = vu0_add_xyz(mover->f120, clamped);
        mover->fBC = len3(mover->f120);
        if (mode == 0 && mover->fE0 <= mover->f28 && mover->fA0 < mover->fBC) {
            f32 ratio = mover->fA0 / mover->fBC;

            mover->fBC = mover->fA0;
            mover->f120 = vu0_scale_xyz(mover->f120, vu0_float_x(ratio));
        }
    } else {
        mover->f7C = mover->f7C + mover->f24 * 0.00040000002f;
        mover->f120 = vu0_set_z(mover->f120, vu0_float_x(-mover->f7C));
        {
            vu0_store_x(&mover->fBC, root3(mover->f120));
        }
    }

    stuck = 0;
    if (!(mover->flags & 0x400)) {
        f32 half = mover->fBC * 0.5f;

        if (moby_motion_collide(moby, mover, 0) != 0 && mover->fBC < half) {
            stuck = 1;
        }
    }

    if (!(mover->flags & 0x800)) {
        if (0.0f < mover->fBC || mover->f54 != 0 || mover->f50 != 0 || mover->fF0 < 4) {
            {
                vu0_q step = *(vu0_q *)&mover->f120;

                probe.q = vu0_add_xyz(moby->pos, step);
            }
            {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&mover->f120, mover->f78 * 0.5f);

                next = vu0_add_xyz(moby->pos, step);
            }
            moby_motion_find_ground(moby, mover, &next, 0.0f);
            hit = 0;
            if (mode == 0 && mover->fF0 != 0 && !(mover->flags & 0x80) && mover->fE8 >= 0) {
                hit = (mover->f18 >> mover->fE8) & 1;
            }
            too_high = 0;
            {
                if (mode == 0 && mover->fF0 != 0 && (mover->flags & 2) && mover->fE4 < vec_z(moby->pos) - mover->f14) {
                    too_high = 1;
                }
                low = 0;
                if (mode == 0 && mover->fF0 != 0 && (mover->flags & 2) && mover->fE0 > mover->f28 && mover->fE4 < vec_z(moby->pos)) {
                    low = 1;
                }
                block = low;
                below_ground = vu0_lane_z(moby->pos) + mover->f10 < mover->fE4;
                area_index = func_00483D60(moby, mover);
                leaves_area = 0;
                if (area_index != -1 && area_contains_point(moby->pos, area_index) != 0) {
                    leaves_area = area_contains_point(probe.q, area_index) == 0;
                }
            }
            if (low) {
                vu0_q step = vu0_resize_copy(*(vu0_q *)&mover->f120, mover->f78);
                vu0_q p = vu0_add_xyz(moby->pos, step);
                f32 ground = collision_ground_height(p, 0, moby, mover->f10 + 0.1f, 32.0f);
                s32 flag = 0;

                if (((f32 *)&moby->pos)[2] + mover->f10 < ground) {
                    flag = 1;
                } else if (ground < ((f32 *)&moby->pos)[2] - mover->f14) {
                    flag = 1;
                } else {
                    if (mover->f28 < func_00454208(vec_z(D_00239880), len2(D_00239880))) {
                        flag = 1;
                    }
                }
                block = flag;
            }
            if (hit != 0 || too_high != 0 || below_ground != 0 || block != 0 || leaves_area != 0) {
                mover->fBC = 0.0f;
                mover->f120 = (vu0_q)0;
                stuck = 1;
                moby_motion_find_ground(moby, mover, &moby->pos, mover->fBC);
            } else {
                moby->pos = probe.q;
                moby_motion_find_ground(moby, mover, &probe.q, 0.0f);
            }
        }
    } else {
        {
            vu0_q step = *(vu0_q *)&mover->f120;

            moby->pos = vu0_add_xyz(moby->pos, step);
        }
    }

    {
        f32 lift = 0.05f;
        u8 landed;

        if (mode != 0) {
            lift = 0.0f;
        }
        landed = less(mover->fE4 + lift, vec_z(moby->pos));
        if (landed) {
            mover->fF0 = 0;
            mover->fCC = 0.0f;
            mover->fF4++;
        } else {
            moby->pos = vu0_set_z(moby->pos, vu0_float_x(mover->fE4));
            mover->fF4 = 0;
            if (++mover->fF0 == 1) {
                mover->fCC = mover->f7C;
            } else {
                mover->fCC = 0.0f;
            }
            if (mover->fE0 < mover->f28) {
                mover->f7C = 0.0f;
            }
        }
    }

    if (mode == 0 && !(mover->state & 0xC)) {
        if ((u8)far2(mover->f130, moby->pos)) {
            mover->f130 = moby->pos;
            mover->f130 = vu0_set_w(mover->f130, vu0_w_bits(0x3F800000));
        } else if ((u8)far2(goal, moby->pos)) {
            vu0_q q = vu0_add_w(mover->f130, vu0_const_x(0xBCD88755));

            mover->f130 = q;
            if (vec_w(q) <= 0.0f) {
                stuck = 1;
            }
        }
    }

    if (stuck) {
        if (++mover->f20 >= 8) {
            mover->state |= 0x200;
        }
    } else {
        mover->f20 = 0;
        mover->state &= ~0x200;
    }
    if (mover->fF0 == 1) {
        mover->state |= 0x800;
    }
    if (mover->fBC != old_speed || mover->fDC != oldDC || mover->fD8 != oldD8 || mover->fB8 != old_wanted_speed || mover->fF0 == 1 || mover->fF4 == 1) {
        mover->changed = 1;
    }
    mover->state |= 0x100000;
    return 1;
}
