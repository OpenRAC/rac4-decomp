/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char pad00[0x10];
    vu0_q position;
    char pad20[0x12];
    s16 radius;
} Shot;

typedef struct {
    char pad00[0x250];
    vu0_q velocity;
} Vehicle;

typedef struct {
    char pad0000[0xE0];
    vu0_q position;
    char pad00F0[0x60];
    vu0_q velocity;
    char pad0160[0x246C];
    s32 state;
    char pad25D0[4];
    s32 stateKind;
    char pad25D8[0x918];
    struct Moby *moby;
    Vehicle *vehicle;
} Player;

typedef struct {
    char pad00[0x74];
    s32 joint;
} Bone;

typedef struct Moby {
    vu0_q sphere;
    char pad10[0x24];
    u16 mode;
    char pad36[0x76];
    Bone **bones;
} Moby;

typedef struct {
    char pad00[0x20];
    f32 lead;
} Level;

extern Player *hero_pointers[];
extern s32 draw_camera[2];
extern s32 game_difficulty;
extern Level difficulty_scaling_table[];

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern vu0_q moby_random_volume_point(Moby *, s32);
extern vu0_q projectile_lead_side_point(Shot *, vu0_q, f32);
extern vu0_q projectile_intercept_route(vu0_q, Player *, f32);

/* The player that a moby belongs to, or none. */
static __inline__ Player *player_of(Moby *moby) {
    Player *found = 0;
    Player *player;
    s32 i;

    for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
        if (player != 0 && player->moby == moby) {
            found = player;
            break;
        }
    }
    return found;
}

/* Whether the player is in one of the states that follow a set route. */
static __inline__ s32 on_rails(Player *player) {
    s32 result = 0;

    if (player->stateKind == 15 || player->state == 0x27 || player->state == 0x28 || player->state == 0x29 ||
        player->state == 0x2A || player->state == 0x3E || player->state == 0x3F) {
        result = 1;
    }
    return result;
}

static __inline__ Bone *bone_of(Moby *moby) {
    Bone *bone = 0;

    if (moby->bones != 0 && (moby->mode & 0x20)) {
        bone = moby->bones[0];
    }
    return bone;
}

static __inline__ vu0_q center_of(Moby *moby) {
    Bone *bone = bone_of(moby);

    if (bone != 0) {
        return moby_random_volume_point(moby, bone->joint);
    } else {
        vu0_q v = vu0_scale_xyz(moby->sphere, vu0_const_x(0x3A800000));
        return vu0_set_w(v, vu0_unit_r());
    }
}

static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_square(v), vu0_ones(), acc);

    return vu0_sqrt(sum, saved);
}

static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Return the point a shot has to be steered at to meet its target, from the target's present position and velocity. */
vu0_q projectile_lead_target(Shot *shot, Moby *target, vu0_q offset, f32 pace, f32 share) {
    vu0_q from = vu0_add_xyz(shot->position, vu0_from_quad(offset));
    Player *player = player_of(target);
    vu0_q to;
    vu0_q velocity;
    vu0_q gap;
    vu0_q heading;
    vu0_q result;
    s32 clear;
    f32 limit;
    f32 speed;
    f32 range;
    f32 cosine;
    f32 along;
    f32 miss;
    f32 reach;
    f32 closing;
    f32 meet;

    if (player != 0) {
        if ((u8)on_rails(player)) {
            return projectile_intercept_route(from, player, pace);
        }
        to = player->position;
        if (player->vehicle != 0) {
            velocity = player->vehicle->velocity;
        } else {
            velocity = player->velocity;
        }
    } else {
        return center_of(target);
    }
    clear = effect_sphere_is_visible(draw_camera, &shot->position, shot->radius, 5.0f) == -1;
    limit = share + difficulty_scaling_table[game_difficulty].lead;
    limit = limit > 1.0f ? 1.0f : limit;
    gap = vu0_sub_xyz(to, from);
    speed = vu0_read_x(length_of(velocity));
    if (speed < 0.001f) {
        if (clear) {
            return projectile_lead_side_point(shot, to, limit);
        }
        return to;
    }
    heading = vu0_scale_xyz(velocity, vu0_float_x(1.0f / speed));
    range = vu0_read_x(length_of(gap));
    gap = vu0_scale_xyz(gap, vu0_float_x(1.0f / range));
    cosine = dot_of(gap, heading);
    if (cosine > 0.9f || cosine < -0.9f) {
        if (clear) {
            return projectile_lead_side_point(shot, to, limit);
        }
        return to;
    }
    along = cosine * speed;
    miss = sqrt_asm(speed * speed - along * along);
    reach = 0.0f;
    if (miss < pace) {
        reach = sqrt_asm(pace * pace - miss * miss);
    }
    closing = reach - along;
    meet = range / closing;
    if (closing < 0.0f) {
        meet = 100.0f;
    }
    if (clear) {
        result = projectile_lead_side_point(shot, vu0_add_xyz(to, vu0_scale_xyz(velocity, vu0_float_x(meet))), limit);
    } else {
        result = vu0_add_xyz(to, vu0_scale_xyz(velocity, vu0_float_x(meet * limit)));
    }
    return result;
}
