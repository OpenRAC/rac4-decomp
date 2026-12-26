/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0x10];
    Vec pos;
    u8 pad20[0x54 - 0x20];
    u8 sequence;
} Moby;

typedef struct {
    u8 pad0[0x14];
    f32 height;
    u8 pad18[0x2E - 0x18];
    s16 team;
    u8 range;
    u8 priority;
    u8 height8;
} Record;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x44 - 0xC];
    f32 gain;
    f32 limit;
    u8 pad4C[0xB0 - 0x4C];
} Spring;

typedef struct {
    u8 pad0[0x20];
    vu0_q m[4];
    u8 pad60[0xA0 - 0x60];
    Vec pos;
    f32 angles[4];
    u8 padC0[0x39C - 0xC0];
    s16 f39C;
    u8 pad39E[0x5F0 - 0x39E];
    s32 auto_aim_target;
    u8 pad5F4[0x930 - 0x5F4];
    Spring waist;
    Spring chest;
    Spring neck;
    u8 padB40[0x1848 - 0xB40];
    Moby *gunTarget;
    u8 pad184C[0x25C4 - 0x184C];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 type;
    u8 pad25D8[0x265A - 0x25D8];
    u8 firing;
    u8 pad265B[0x2DEC - 0x265B];
    Moby *lookAt;
    u8 pad2DF0[0x2EF0 - 0x2DF0];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
    s32 team;
} Player;

extern s32 game_frame_count;
typedef struct {
    f32 rate;
} Rate;
extern Rate hero_motion_rate_scale;
extern Moby *moby_aim_candidates[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_distance(f32, f32);
extern Record *moby_get_damage_vars(Moby *);
extern void hero_apply_gravity(Player *, vu0_q *, vu0_q *, f32);

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Turns a point from a player's own axes to the level's. */
static __inline__ void player_point(Player *player, vu0_q *v) {
    vu0_q local[1];

    *v = vu0_turn4(*v, player->m);
    local[0] = *v;
    *v = vu0_add_xyz(*v, player->pos.q);
}

/* The same by value. */
static __inline__ vu0_q point_of(Player *player, vu0_q v) {
    vu0_q local[1];

    local[0] = vu0_turn4(v, player->m);
    return vu0_add_xyz(local[0], player->pos.q);
}

/* A gain for the frame rate and a player's size. */
static __inline__ f32 scaled(f32 rate, f32 value, f32 scale) {
    return rate * value * scale;
}

/* Sets the two gains of a joint's spring for a player's size. */
#define SET_GAINS(player, spring, stiff, damp)                       \
    {                                                                \
        f32 gain_ = scaled(D_0021DDEC.rate, stiff, (player)->scale); \
        f32 limit_ = scaled(D_0021DDEC.rate, damp, (player)->scale); \
        (player)->spring.gain = gain_;                               \
        (player)->spring.limit = limit_;                             \
    }

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* Turns a player's chest and waist to the target of the gun, or the neck to the nearest thing worth a look, picked every eighth frame. */
void hero_update_look_turn(Player *player) {
    s32 gun = 0;

    if (player->gunTarget != 0)
        gun = player->auto_aim_target == 0;
    if (player->type != 1 && player->type != 4 && player->type != 2 && player->type != 7 && player->type != 0) {
        player->gunTarget = 0;
        player->lookAt = 0;
        return;
    }
    if (player->state == 0x2E)
        return;
    if (player->firing != 0)
        player->lookAt = 0;
    if (!gun) {
        if (player->moby->sequence == 0x65)
            return;
        if (player->index % 8 == (game_frame_count + 4) % 8) {
            f32 bestScore = 100000000.0f;
            f32 bestPriority = 0.0f;
            Moby *best = 0;
            Moby *moby;
            s32 i;

            for (i = 0; (moby = moby_aim_candidates[i]) != 0; i++) {
                Record *record = moby_get_damage_vars(moby);
                f32 distance, yaw, pitch, score, priority;

                if (record == 0)
                    continue;
                if (record->team == player->team)
                    continue;
                distance = length_xy(vu0_sub_xyz(player->pos.q, moby->pos.q));
                if (distance > record->range)
                    continue;
                yaw = angle_distance(math_atan2(vec_x(moby->pos.q) - vec_x(player->pos.q), vec_y(moby->pos.q) - vec_y(player->pos.q)), player->angles[2]);
                if (yaw > 1.9198622f)
                    continue;
                pitch = math_atan2(length_xy(vu0_sub_xyz(moby->pos.q, player->pos.q)), vu0_lane_z(player->pos.q) - moby->pos.f[2]);
                if (fabs_asm(pitch) > 1.0471976f)
                    continue;
                score = yaw * distance + distance;
                if (moby == player->lookAt) {
                    score -= 1.5f;
                    score = MAX(score, 0.0f);
                }
                priority = record->priority;
                if (priority > bestPriority || score < bestScore) {
                    bestPriority = priority > bestPriority ? priority : bestPriority;
                    bestScore = score;
                    best = moby;
                }
            }
            player->lookAt = best;
        }
        if (player->lookAt != 0) {
            vu0_q eye, target;

            eye = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F99999A, 0));
            player_point(player, &eye);
            target = player->lookAt->pos.q;
            hero_apply_gravity(player, &target, &target, -0.5f);
            if (coll_test_line(&eye, &target, 2, 0, 0))
                player->lookAt = 0;
        }
    }
    if (player->lookAt != 0 || gun) {
        Moby *aim = player->lookAt;
        Record *record;
        vu0_q target;
        vu0_q eye;
        f32 turn, tilt;

        if (gun)
            aim = player->gunTarget;
        target = aim->pos.q;
        record = moby_get_damage_vars(aim);
        if (record != 0) {
            if (gun)
                target = vu0_add_z(target, vu0_load_x(record->height));
            else
                target = vu0_add_z(target, vu0_float_x(record->height8 * 0.125f));
        }
        if (gun) {
            vu0_q xy = vu0_pair_const_q(0x3F000000, 0);
            vu0_q zw = vu0_pair_const_q(0x3F0CCCCD, 0);

            eye = vu0_join(xy, zw);
            eye = point_of(player, eye);
        } else {
            vu0_q xy = vu0_pair_const_q(0x3E99999A, 0);
            vu0_q zw = vu0_pair_const_q(0x3F59999A, 0);

            eye = vu0_join(xy, zw);
            eye = point_of(player, eye);
        }
        turn = angle_sub(math_atan2(vu0_lane_x(target) - vec_x(eye), vu0_lane_y(target) - vec_y(eye)), player->angles[2]);
        tilt = math_atan2(length_xy(vu0_sub_xyz(target, eye)), vec_z(eye) - vu0_lane_z(target));
        turn = MIN(turn, 1.0297443f);
        turn = MAX(turn, -1.0297443f);
        tilt = MIN(tilt, 0.610865235f);
        tilt = MAX(tilt, -0.436332315f);
        if (player->f39C >= -2) {
            turn = MIN(turn, 0.296705961f);
            turn = MAX(turn, -0.296705961f);
            tilt = 0.0f;
        }
        if (gun) {
            SET_GAINS(player, chest, 0.037f, 0.3f);
            player->chest.z = turn;
            SET_GAINS(player, waist, 0.037f, 0.3f);
            player->waist.y = tilt;
        } else {
            SET_GAINS(player, neck, 0.021f, 0.27f);
            player->neck.y = tilt;
            player->neck.z = turn * 0.7f;
            SET_GAINS(player, chest, 0.014f, 0.3f);
            player->chest.z = player->neck.z * 0.55f;
        }
    }
    player->gunTarget = 0;
}
