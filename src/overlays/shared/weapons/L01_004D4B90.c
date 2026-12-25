/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 index[2];
} Joints;

typedef struct {
    u32 flags;
    u8 pad4[0x20 - 4];
    vu0_q velocity;
    u8 pad30[0xA0 - 0x30];
    vu0_q position;
    u8 padB0[0x25CC - 0xB0];
    s32 state;
} Player;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Entry;

typedef struct Moby Moby;

typedef struct {
    vu0_q q;
} Aim;

typedef struct {
    u8 pad0[0x310];
    Moby *target;
    u8 pad314[4];
    s32 cooldown_left;
    s32 team;
    s32 homing;
    s32 damage;
    s32 cooldown;
    f32 speed;
    f32 f330;
    s32 turn;
    s32 life;
    u8 pad33C[4];
    f32 f340;
    u8 pad344[8];
    f32 f34C;
} Vars;

struct Moby {
    vu0_q sphere;
    vu0_q position;
    u8 pad20[4];
    Entry *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
};

extern Joints node_turret_muzzle_joints[];
s32 node_turret_bolt_color = 0x60805020;
s32 node_turret_bolt_color_team0 = 0x60FF1010;
s32 node_turret_bolt_color_team1 = 0x30101030;
s32 node_turret_bolt_glow_color = 0x201810;
s32 node_turret_bolt_glow_color_team0 = 0x7F1010;
s32 node_turret_bolt_glow_color_team1 = 0x101030;
extern u32 D_00220620;
extern u32 D_00220628;
extern Moby *coll_hit_moby[];
extern vu0_q D_00242360;

extern s32 timer_tick(s32 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Player *func_005112C8(Moby *);
extern s32 func_L01_004D2B18(void *);
extern Moby *shot_1b1e_spawn(void *, vu0_q *, vu0_q *, s32, s32, f32, f32, void *, s32, f32, s32);
extern void *func_L01_004D71B0(void *, vu0_q, vu0_q, s32, s32, f32, f32, f32);

/* Returns the distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];
    vu0_q delta = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(delta), ones), saved));
}

/* Returns the object when its type field is 0, else 0. */
static __inline__ Player *live_player(Player *object) {
    Player *player = 0;

    if (object != 0) {
        player = ((object->flags & D_00220628) >> D_00220620) == 0 ? object : 0;
    }
    return player;
}

/* The vector v with the wanted length, or zero if it has none. The copy that is scaled is made behind the square root. */
static __inline__ vu0_q resize_first(const vu0_q *v, f32 length, vu0_q weight) {
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 nonzero, word, q;

    sum = vu0_sum_lo_xyz(vu0_square(*v), weight);
    word = vu0_word(length);
    scale = vu0_word_x(word);
    vu0_rsqrt_by(scale, sum, q);
    r = *v;
    saved[0] = sum;
    nonzero = vu0_low_word(sum);
    if (nonzero) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(*v);
    }
    return out;
}

/* Returns a vector with x, y and z multiplied by a factor. */
static __inline__ vu0_q scaled(const vu0_q *v, f32 scale) {
    return vu0_scale_xyz(*v, vu0_float_x(scale));
}

/* Returns the offset from one point to another. */
static __inline__ vu0_q way_to(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* Fires a turret once its pause is over and it has a target, from one barrel or from both: aims from the muzzle, ahead of a
 * player in state 0x37, and sends off a homing missile or a plain bolt in the colours of its team. */
void func_L01_004D4B90(Moby *moby) {
    Vars *pvars = moby->pvars;
    s32 count = moby->class_id == 0x2556 ? 2 : 1;
    s32 i;

    if (timer_tick(&pvars->cooldown_left) == 0) {
        return;
    }
    if (pvars->target == 0) {
        return;
    }
    {
        Joints joints = node_turret_muzzle_joints[0];

        for (i = 0; i < count; i++) {
            vu0_q rows[4];
            vu0_q muzzle, near, far, forward, ones;
            Aim direction;

            moby_set_state(moby, 5, -1);
            moby_joint_world_matrix(moby, joints.index[i], rows);
            muzzle = rows[3];
            forward = rows[1];
            if (moby->class_id == 0x2556) {
                forward = vu0_scale_lit(rows[0], -1.0f);
            }
            ones = vu0_ones();
            near = resize_first(&forward, -2.0f, ones);
            near = vu0_add_xyz(near, muzzle);
            ones = vu0_ones();
            far = vu0_resize_by(&forward, -120.0f, ones);
            far = vu0_add_xyz(far, muzzle);
            moby->f98 = 0;
            if (coll_test_sphere(&muzzle, 1, 0, 0, 1.5f) && coll_hit_moby[0] != 0 && coll_hit_moby[0] == pvars->target) {
                vu0_q place = vu0_scale_lit(coll_hit_moby[0]->sphere, 0.0009765625f);

                place = way_to(&muzzle, &place);
                direction.q = place;
            } else if (coll_test_line(&near, &far, 0, 0, 0)) {
                Player *player;
                vu0_q hit;

                hit = D_00242360;
                hit = way_to(&muzzle, &hit);
                direction.q = hit;
                player = live_player(func_005112C8(pvars->target));
                if (player != 0 && player->state == 0x37) {
                    vu0_q lead;
                    f32 time;

                    ones = vu0_ones();
                    time = distance(near, player->position, ones);
                    time /= pvars->speed * 0.016666668f;
                    lead = player->velocity;
                    lead = scaled(&lead, time * (3.0f * 0.016666668f));
                    lead = vu0_add_xyz(D_00242360, lead);
                    lead = way_to(&muzzle, &lead);
                    direction.q = lead;
                }
            } else {
                direction.q = way_to(&muzzle, &far);
            }
            ones = vu0_ones();
            direction.q = vu0_resize_word_by(&direction.q, pvars->speed * 0.016666668f, &ones);
            moby->f98 = moby->f24->f10;
            if (pvars->homing) {
                s32 life = pvars->life;
                s32 frames;

                if (func_L01_004D2B18(pvars->target)) {
                    frames = (s32)(pvars->f34C / pvars->speed * 60.0f) + 20;
                } else {
                    frames = (s32)(pvars->f340 / pvars->speed * 60.0f) + 10;
                }
                shot_1b1e_spawn(moby, &muzzle, &direction.q, pvars->damage, 0x80FFFFFF, 3.0f, pvars->turn * 0.017453292f * 0.016666668f, pvars->target, life < frames ? frames : life, pvars->f330, pvars->team);
            } else {
                s32 core = node_turret_bolt_color;
                s32 glow = node_turret_bolt_glow_color;

                if (pvars->team == 0) {
                    core = node_turret_bolt_color_team0;
                    glow = node_turret_bolt_glow_color_team0;
                } else if (pvars->team == 1) {
                    core = node_turret_bolt_color_team1;
                    glow = node_turret_bolt_glow_color_team1;
                }
                func_L01_004D71B0(moby, muzzle, direction.q, core, glow, pvars->damage, 1.0f, 25.0f);
            }
        }
    }
    pvars->cooldown_left = pvars->cooldown;
}
