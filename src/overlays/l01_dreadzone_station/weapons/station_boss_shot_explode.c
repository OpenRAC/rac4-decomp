/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x20];
    s16 class_id;
} Moby;
typedef struct { s64 lo, hi; } __attribute__((aligned(16))) Quad;
typedef struct { s32 removal_timer; u8 pad4[4]; s32 owner; u8 padC[8]; f32 damage; } BossShotVars;
typedef struct { u8 pad0[0x2F14]; s32 owner; } Player;
typedef struct {
    vu0_q way;
    Moby *source;
    s32 flags;
    s8 f18;
    s8 f19;
    s16 source_class;
    f32 damage;
    s32 f20;
    u8 pad24[0xC];
} DamageRecord;

s32 station_boss_shot_light[1] = {-1};
extern s32 D_00222B50[2];
extern Player *hero_pointers[];

extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern s32 explosion_spawn(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, DamageRecord *, f32);
extern void point_light_remove(s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ s32 owner_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player != NULL ? player->owner : -1;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ void hit_around(DamageRecord *hit, vu0_q *position, Moby *moby, s32 owner, f32 radius) {
    player_mobys_restore_collision_except(owner_of(owner));
    coll_test_sphere(position, 0x1000, moby, hit, radius);
    player_mobys_clear_collision();
}

/* Explodes the shot: plays a sound, spawns the explosion, damages what is within 0.75, hides the
   moby, removes its light and sets a 30 frame timer. Returns 1. */
s32 station_boss_shot_explode(Moby *moby, BossShotVars *vars) {
    DamageRecord hit;
    f32 damage;

    sound_play_class_on_moby(8, 0, moby, 0x2510);
    damage = vars->damage;
    explosion_spawn(moby->position, 0.5f, 0.0f, 1, 25, 20, 20, 20, 5, 2, damage, 0.75f,
                  0, 1, 0, 0, 0, 0, 0x88801, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                  0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
    hit.source = moby;
    hit.flags = 0x80800;
    hit.damage = damage;
    hit.f20 = 1;
    hit.way = *(vu0_q *)D_00222B50;
    hit.way = unit_of(hit.way);
    hit.way = vu0_set_w(hit.way, vu0_w_bits(0x45AFDF66));
    hit.f18 = 3;
    hit.f19 = 3;
    hit.source_class = moby->class_id;
    hit_around(&hit, &moby->position, moby, vars->owner, 0.75f);
    vars->removal_timer = 30;
    moby->f31 = 0;
    moby->collision = 0;
    moby->mode_flags |= 1;
    if (station_boss_shot_light[0] != -1) {
        point_light_remove(station_boss_shot_light[0]);
        station_boss_shot_light[0] = -1;
    }
    return 1;
}
