/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x40];
    vu0_q velocity;
    u8 pad50[0x10];
    vu0_q up;
    u8 pad70[0x10];
    s16 f80;
    s16 f82;
    u8 pad84[0x28];
    s32 sound_handle;
    u8 padB0[0x10];
    u16 owner_index;
    u8 padC2[0x13E];
    s32 f200;
} MineVars;
struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    MineVars *vars;
};
typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
    u8 pad160[0x18C];
    Moby *f2EC;
    u8 pad2F0[8];
    s16 f2F8;
    u8 pad2FA[0x2BF6];
    Moby *moby;
} Hero;
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} SoundInstance;
typedef struct { vu0_q f0; vu0_q f10; vu0_q f20; } Hit;

extern Hit coll_hit_point;
extern vu0_q coll_hit_normal;
extern Hero *hero_get_by_index(s32);
extern vu0_q vector_random_in_box(f32);
extern SoundInstance *sound_from_handle(s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern f32 rand_range_pal(f32, f32);
extern s32 moby_pvar_header_word08(Moby *);
extern void up_vector_on_magnetic_surface(Hero *, vu0_q *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);

/* Whether a sound of a kind still plays for a moby. */
static __inline__ s32 is_playing(s32 kind, Moby *moby) {
    s32 result = 0;
    SoundInstance *sound = sound_from_handle(kind);

    if (sound != 0 && moby == sound->moby) {
        result = sound->f10 != 0;
    }
    return result;
}

/* Gives a vector the z of another. */
static __inline__ void level_with(vu0_q *v, vu0_q other) {
    *v = vu0_copy_z(*v, other);
}

/* Throws a mine from a position: a little random spread on its velocity, its up direction and timer, and off a wall in between. */
void mine_throw(vu0_q *position, Moby *moby, vu0_q *velocity) {
    Hero *hero = 0;
    MineVars *vars = moby->vars;
    vu0_q aim;
    vu0_q spread;
    vu0_q away;

    if (vars->owner_index < 10) {
        hero = hero_get_by_index((s16)vars->owner_index);
    }
    if (hero == 0) {
        return;
    }
    spread = vector_random_in_box(1.0f);
    moby->state = 1;
    if (!is_playing(3, moby)) {
        vars->sound_handle = sound_play_moby_pal(3, 4, moby);
    }
    spread = vu0_resize_at(&spread, rand_range_pal(0.00020000001f, 0.002f));
    vars->velocity = vu0_add_xyz(spread, *velocity);
    if (hero->f2EC != 0 && moby_pvar_header_word08(hero->f2EC) != 0) {
        vu0_q push = hero->f150;

        vars->velocity = vu0_add_xyz(vars->velocity, push);
    }
    vars->f80 = 0xDC;
    moby->position = *position;
    vars->f82 = hero != 0 && hero->f2F8 != 0 ? -1 : 1;
    up_vector_on_magnetic_surface(hero, &moby->position, &vars->up);
    vars->up = vu0_resize_at(&vars->up, 0.00472f);
    aim = hero->moby->position;
    level_with(&aim, *position);
    if (vars->f200 == 0 && coll_test_line(&aim, position, 0x82, hero->moby, 0) != 0) {
        moby->position = coll_hit_point.f0;
        away = vu0_resize_at(&coll_hit_point.f20, 0.0038800002f);
        moby->position = vu0_add_xyz(moby->position, away);
        vars->velocity = vector_reflect_off_plane(vars->velocity, coll_hit_normal);
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F19999A));
    }
}
