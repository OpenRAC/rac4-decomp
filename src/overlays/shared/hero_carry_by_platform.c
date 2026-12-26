/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Object Object;

typedef struct {
    f32 f0, f4, f8, fC;
} __attribute__((aligned(16))) Angles;

typedef struct {
    u8 p0[0x3C];
    s32 f3C;
} Mesh;

typedef struct {
    u8 p0[0xA0];
    vu0_q position;
    f32 fB0[2];
    f32 yaw;
    f32 fBC;
    u8 pC0[0x140 - 0xC0];
    vu0_q f140;
    u8 p150[0x190 - 0x150];
    vu0_q f190;
    vu0_q f1A0;
    u8 p1B0[0x204 - 0x1B0];
    f32 radius;
    u8 p208[0x2EC - 0x208];
    Object *f2EC;
    u8 p2F0[0x2FE - 0x2F0];
    s16 airborne_frames;
    u8 p300[0x310 - 0x300];
    vu0_q f310;
    vu0_q f320;
    vu0_q f330;
    u8 p340[0x350 - 0x340];
    vu0_q f350;
    Object *f360;
    union {
        s32 word;
        u8 low;
    } f364;
    u8 p368[0x370 - 0x368];
    s32 state_frames;
    u8 p374[0x3D4 - 0x374];
    s16 f3D4;
    u8 p3D6[0x3E2 - 0x3D6];
    s16 platform_turn_block_timer;
    u8 p3E4[0x17A4 - 0x3E4];
    f32 yaw_rate;
    u8 p17A8[0x1D0C - 0x17A8];
    u8 jump_landed_frames;
    u8 p1D0D[0x1D1C - 0x1D0D];
    s16 takeoff_frames;
    u8 p1D1E[0x1DA0 - 0x1D1E];
    vu0_q f1DA0;
    u8 p1DB0[0x1DC4 - 0x1DB0];
    f32 ledge_yaw;
    u8 p1DC8[0x1DD8 - 0x1DC8];
    Object *ledge_moby;
    u8 p1DDC[0x25C4 - 0x1DDC];
    f32 time_scale;
    u8 p25C8[0x25CC - 0x25C8];
    s32 state;
    u8 p25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 p25D8[0x2662 - 0x25D8];
    u8 f2662;
    u8 p2663[0x2EF0 - 0x2663];
    Object *moby;
} Hero;

extern f32 seconds_per_frame_squared;
extern Mesh *moby_pvar_header_word08(Object *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern s32 platform_move_pose(Object *, Object *, vu0_q, void *, vu0_q *, void *);
extern s32 joint_to_local_frame(Object *, Object *, vu0_q, void *, vu0_q *, void *);
extern s32 moby_joint_offset_to_world(Object *, Object *, vu0_q, void *, vu0_q *, void *);

/* The length of a vector. */
static inline f32 length_xyz(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector on the ground plane, in the x lane. */
static inline vu0_q root_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

/* Whether the hero is to be held in the platform's own frame. */
static inline s32 is_held(Hero *hero, s32 still) {
    s32 held = 0;

    if ((still && length_xyz(hero->f1A0) == 0.0f && hero->airborne_frames == 0 && hero->f3D4 == 0) || hero->state_type == 3) {
        held = 1;
    }
    return (u8)held;
}

/* Sets a point. */
static inline void start(vu0_q *point, vu0_q v) {
    *point = v;
}

/* Moves a point on the ground plane. */
static inline void push(vu0_q *point, f32 x, f32 y) {
    *point = vu0_add_xy(*point, pcpyld_asm(0, vu0_quad_xy(x, y)));
}

/* The way from one place to another. */
static inline vu0_q offset(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Carries the hero with the moving platform he stands on or last left: adds its move this frame to his own and its
   turn to his yaw, and holds him in the platform's frame while he stands still. Off the platform the carry dies away. In the arm for state 3 the second point is read before it
   is set, as on the disc (lqc2 of its slot 0x100(sp)): only its w is left. */
void hero_carry_by_platform(Hero *hero) {
    Angles turn;
    vu0_q carry, position;
    f32 rise, length;
    Mesh *mesh;
    s32 mode = 0;
    s32 still = 0;
    f32 air = 0.0f;
    f32 old_yaw = hero->yaw;
    s32 vf15;

    if (hero->state_type == 0 || hero->state_type == 12) {
        still = hero->state != 0x66;
    }
    if (hero->state_type == 4) {
        if (hero->jump_landed_frames != 0) {
            still = 1;
        }
    }
    if (hero->airborne_frames == 0) {
        if (hero->f2EC != 0) {
            mode = 1;
            if (hero->f360 != hero->f2EC) {
                hero->f364.word &= ~1;
            }
            hero->f360 = hero->f2EC;
        } else {
            hero->f360 = 0;
            hero->f364.word &= ~1;
            hero->f364.word &= ~2;
        }
    } else if (hero->state == 0x1B && hero->ledge_moby != 0) {
        hero->f360 = hero->ledge_moby;
        mode = 1;
    } else if (hero->state_type == 3 && hero->ledge_moby != 0) {
        hero->f360 = hero->ledge_moby;
        mode = 1;
    } else if (hero->f360 != 0) {
        air = (f32)hero->airborne_frames;
        mode = 1;
        if (hero->state_type == 4) {
            if (hero->state_frames >= hero->takeoff_frames - 1) {
                air = air < 2.0f ? 2.0f : air;
            }
        }
    } else {
        hero->f360 = 0;
        hero->f364.word &= ~1;
        hero->f364.word &= ~2;
    }

    if (mode == 0) {
        return;
    }
    mesh = moby_pvar_header_word08(hero->f360);
    if (mesh == 0) {
        return;
    }

    if (is_held(hero, still)) {
        if ((hero->f364.low ^ 1) & 1) {
            if (hero->state_type == 3) {
                {
                    Angles spare;
                    f32 pair[4];
                    vu0_q point, other;

                    start(&point, hero->f1DA0);
                    vu0_sin_cos(angle_add(hero->ledge_yaw, 3.1415925f), pair, vf15);
                    push(&point, pair[1] * hero->radius, pair[0] * hero->radius);
                    point = vu0_sub_z(point, vu0_const_x(0xBFB70A3D));
                    platform_move_pose(hero->moby, hero->f360, hero->f1DA0, hero->fB0, &other, &spare);
                    platform_move_pose(hero->moby, hero->f360, point, hero->fB0, &point, &spare);
                    joint_to_local_frame(hero->moby, hero->f360, hero->f1DA0, hero->fB0, &hero->f310, &spare);
                    joint_to_local_frame(hero->moby, hero->f360, point, hero->fB0, &hero->f330, &spare);
                }
            } else if (mesh->f3C & 4) {
                {
                    Angles spare;

                    joint_to_local_frame(hero->moby, hero->f360, hero->position, hero->fB0, &hero->f310, &spare);
                }
            } else {
                {
                    Angles spare, angles;
                    vu0_q point;

                    platform_move_pose(hero->moby, hero->f360, hero->position, hero->fB0, &point, &angles);
                    joint_to_local_frame(hero->moby, hero->f360, point, &angles, &hero->f310, &spare);
                }
            }
            hero->f364.word |= 1;
        }
    } else {
        hero->f364.word &= ~1;
    }

    if (still && hero->yaw_rate == 0.0f && hero->airborne_frames == 0) {
        if (!(hero->f364.word & 2)) {
            vu0_q point;

            joint_to_local_frame(hero->moby, hero->f360, hero->position, hero->fB0, &point, &hero->f320);
            hero->f364.word |= 2;
        }
    } else {
        hero->f364.word &= ~2;
    }

    if (hero->f364.word & 3) {
        mode = 2;
    }
    carry = vu0_zero_r();
    if (air != 0.0f) {
        s32 flags;
        vu0_q flat;

        flat = root_xy(hero->f350);
        rise = vec_z(hero->f350);
        vu0_store_x_late(length, flat);
        flags = mesh->f3C;
        if (!(flags & 2)) {
            f32 rate = 2.0f;

            if (flags & 0x10) {
                rate = 20.0f;
            }
            rate = rate * seconds_per_frame_squared * hero->time_scale;
            {
                f32 fall = 25.0f;

                math_approach(&rise, 0.0f, seconds_per_frame_squared * fall * hero->time_scale * air);
            }
            math_approach(&length, 0.0f, rate * air);
            carry = vu0_resize_xy(&hero->f350, length);
            carry = vu0_set_z(carry, vu0_load_x(rise));
        } else if (hero->f360 != 0) {
            platform_move_pose(hero->moby, hero->f360, hero->position, hero->fB0, &position, &turn);
            if (hero->platform_turn_block_timer == 0) {
                *(vu0_q *)hero->fB0 = *(vu0_q *)&turn;
            }
            carry = offset(hero->position, position);
            hero->f350 = carry;
        } else {
            carry = hero->f350;
        }
    } else if (mode == 1) {
        platform_move_pose(hero->moby, hero->f360, hero->position, hero->fB0, &position, &turn);
        if (hero->platform_turn_block_timer == 0) {
            *(vu0_q *)hero->fB0 = *(vu0_q *)&turn;
        }
        carry = offset(hero->position, position);
        hero->f350 = carry;
    } else if (mode == 2) {
        Angles first, second, third;
        vu0_q place, pin, tip;

        platform_move_pose(hero->moby, hero->f360, hero->position, hero->fB0, &place, &first);
        moby_joint_offset_to_world(hero->moby, hero->f360, hero->f310, &hero->f320, &pin, &second);
        moby_joint_offset_to_world(hero->moby, hero->f360, hero->f330, &hero->f320, &tip, &third);
        if (hero->platform_turn_block_timer == 0) {
            if ((hero->state == 1 || hero->state == 0x1D) && hero->f2662 != 0) {
                hero->yaw = first.f8;
            } else if (hero->f364.word & 2) {
                hero->yaw = second.f8;
            } else {
                hero->yaw = first.f8;
            }
        }
        if (hero->f364.word & 1) {
            if (hero->state_type == 3) {
                {
                    f32 pair[4];
                    vu0_q point;

                    vu0_sin_cos(hero->ledge_yaw, pair, vf15);
                    point = vu0_set_xyz(
                        point, vu0_pack(vu0_pair_floats(pair[1] * 0.45f, pair[0] * 0.45f), vu0_pair_const(0, 0)));
                    point = vu0_add_xyz(point, tip);
                    point = vu0_add_z(point, vu0_const_x(0xBFB70A3D));
                    carry = vu0_sub_xyz(place, hero->position);
                    hero->f1DA0 = point;
                    hero->ledge_yaw = math_atan2(vec_x(pin) - vec_x(tip), vec_y(pin) - vec_y(tip));
                }
            } else {
                carry = offset(hero->position, pin);
                {
                    f32 distance = length_xyz(carry);

                    if (distance < 0.0001f) {
                        hero->position = pin;
                        carry = vu0_zero_r();
                    } else if (2.0f < distance) {
                        hero->f364.word &= ~2;
                        hero->f364.word &= ~1;
                        carry = vu0_zero_r();
                    }
                }
                hero->f1DA0 = vu0_add_xyz(hero->f1DA0, carry);
                if (0.1f < length_xyz(vu0_sub_xyz(carry, hero->f190))) {
                    hero->f364.word &= ~1;
                }
            }
        } else {
            carry = offset(hero->position, place);
        }
        hero->f350 = carry;
    }
    hero->f140 = vu0_add_xyz(hero->f140, carry);
    old_yaw = angle_sub(hero->yaw, old_yaw);
    hero->f140 = vu0_set_w(hero->f140, vu0_w_float(old_yaw));
}
