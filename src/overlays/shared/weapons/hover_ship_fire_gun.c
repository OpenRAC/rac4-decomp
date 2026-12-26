/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse -fno-rerun-cse-after-loop */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 id;
    u8 pad4[0x2669];
    u8 is_local;
    u8 pad266E[0x8A2];
    s32 index;
} Hero;

typedef struct {
    u8 pad0[0x2B8];
    Hero *first;
    Hero *second;
    u8 pad2C0[0x58];
    f32 gun_damage;
} Vehicle;

typedef struct {
    u8 pad0[0x170];
    Vehicle *vehicle;
    u8 pad174[0x7C];
    u8 f1F0;
} HoverShipGunVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    HoverShipGunVars *vars;
} Moby;

typedef struct {
    u8 pad0[0x90];
    s32 shooter_uid;
} HoverShipShot;

extern void moby_get_aim_point(void *, vu0_q *, s32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern s32 shot_net_note_fired(Hero *, s32, s32, void *, vu0_q *, s32);
extern HoverShipShot *hover_ship_shot_spawn(Vector *, Vector *, Moby *, s32, u32, f32, f32);
extern void hover_ship_shot_set_life(HoverShipShot *, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern vu0_q hover_ship_gun_muzzle_offset[1];
vu0_q *hover_ship_gun_muzzle_offset_ptr = hover_ship_gun_muzzle_offset;
extern s32 is_multiplayer;

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ Vector unit_of(Vector v) {
    Vector r = v;
    s32 acc;

    vu0_normalize_sum(&r.q, vu0_sum_acc(vu0_mul(v.q, v.q), vu0_ones(), acc));
    return r;
}

/* Sets a vector to another one times a matrix. */
static __inline__ void transform(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

/* Fires a shot from a vehicle's gun at a point for whoever sits in it, or reports the hit when it has no colour. */
void hover_ship_fire_gun(Moby *moby, vu0_q *target, void *hit, u32 color) {
    vu0_q m[4];
    Vector start, direction, delta;
    HoverShipGunVars *vars = moby->vars;
    Hero *hero;
    vu0_q step;
    s32 index;
    Hero *first;

    if (vars->vehicle->first == 0 && vars->vehicle->second == 0) {
        return;
    }
    hero = vars->vehicle->second;
    first = vars->vehicle->first;
    if (first != 0) {
        hero = first;
    }
    index = -1;
    if (hero != 0) {
        index = hero->index;
    }
    if (hit != 0) {
        moby_get_aim_point(hit, target, 0);
    }
    step = vu0_sub_xyz(*target, moby->position);
    delta.q = step;
    moby_joint_world_matrix(moby, 8, m);
    transform(&start.q, *hover_ship_gun_muzzle_offset_ptr, m);
    if (is_multiplayer == 1) {
        direction = unit_of(delta);
    } else {
        direction.q = vu0_resize_at(&step, 1.5000001f);
    }
    if (color == 0xFFFFFFFF) {
        shot_net_note_fired(hero, 9, 0, hit, target, 0);
        vars->f1F0 = 0xF;
    } else {
        HoverShipShot *shot = hover_ship_shot_spawn(&start, &direction, moby, index, color, 8.0f, vars->vehicle->gun_damage);

        if (shot != 0) {
            hover_ship_shot_set_life(shot, 0x3C);
            shot->shooter_uid = hero->id;
            if (hero != 0 && hero->is_local == 0) {
                vars->f1F0 = 0xF;
            }
            sound_play_moby(7, 0, moby);
        }
    }
}
