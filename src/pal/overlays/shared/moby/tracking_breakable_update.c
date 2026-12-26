/* cflags: -mvu0-use-vf0-vf5 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 slot;
    u8 pad2D[0x8F];
    s16 type;
    u8 padBE[0x32];
    f32 pitch;
    f32 roll;
    f32 yaw;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x80];
    vu0_q aim;
} Target;

typedef struct {
    u8 pad0[0x10];
    vu0_q velocity;
    u8 pad20[4];
    s32 flags;
    u8 pad28;
    u8 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} HitSlot;

extern HitSlot damage_queue[];
extern f32 D_002213EC;
extern f32 hero_find_nearest(const vu0_q *, Target **);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_throw_debris_piece(Moby *, s32, vu0_q, vu0_q *, vu0_q, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_delete_pal(Moby *);

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    return v < low ? low : v;
}

/* Turns to face a near target (heading and pitch, at a limited rate) and, when hit, breaks: debris thrown
   along the hit and the pieces of the model. */
void tracking_breakable_update(Moby *moby) {
    Target *target;
    f32 distance;
    Hit *hit;

    distance = hero_find_nearest(&moby->position, &target);
    if (target != 0 && distance < 2500.0f) {
        vu0_q offset;
        vu0_q length;

        moby->yaw = angle_lerp(moby->yaw,
                                      math_atan2_pal(vec_x(target->aim) - vec_x(moby->position),
                                                    vec_y(target->aim) - vec_y(moby->position)) - 1.5707964f,
                                      0.06f);
        offset = vu0_sub_xyz(moby->position, target->aim);
        length = length_xy(offset);
        moby->pitch = clamp(angle_lerp(moby->pitch,
                                              math_atan2_pal(vu0_read_x(length), vu0_lane_z(target->aim) - vu0_lane_z(moby->position)),
                                              0.06f),
                            -0.5235988f, 0.5235988f);
    }
    if (moby->slot == 0xFF || (&damage_queue[0] + moby->slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        f32 speed;
        f32 spread;
        vu0_q direction;

        speed = (f32)hit->damage * 14.0f;
        spread = speed * 0.25f;
        speed = rand_range_pal(speed - spread, speed + spread);
        direction = vector_limit_length(vu0_resize_copy(hit->velocity, speed * 0.020000001f), 0.34000003f);
        if (D_002213EC < 0.9f) {
            if (hit->flags & 0x88000) {
                moby_spawn_particles_pal(moby, 0x17, direction, 1, 0x23, -1.0f, 5.0f, 9.0f, 5.0f, 9.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
            } else {
                moby_break_into_pieces(moby, 0x17, direction, 5.0f, 9.0f, 5.0f, 9.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
        } else {
            moby_break_into_pieces(moby, 0x17, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        {
            vu0_q rotation[1];

            rotation[0] = *(vu0_q *)&moby->pitch;
            moby_throw_debris_piece(moby, moby->type, moby->position, rotation, direction, 3);
        }
        breakable_drop_bolts(moby);
        moby_delete_pal(moby);
    }
}
