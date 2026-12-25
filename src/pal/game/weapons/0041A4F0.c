/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x40];
    vu0_q f40;
    u8 pad50[0x10];
    vu0_q f60;
    u8 pad70[0x10];
    s16 f80;
    s16 f82;
    u8 pad84[0x28];
    s32 fAC;
    u8 padB0[0x10];
    u16 fC0;
    u8 padC2[0x13E];
    s32 f200;
} Vars;
struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x8B];
    Vars *vars;
};
typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
    u8 pad160[0x18C];
    Moby *f2EC;
    u8 pad2F0[8];
    s16 f2F8;
    u8 pad2FA[0x2BF6];
    Moby *f2EF0;
} Hero;
typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;
typedef struct { vu0_q f0; vu0_q f10; vu0_q f20; } Hit;

extern Hit D_00239860;
extern vu0_q D_00239880;
extern Hero *hero_get_by_index(s32);
extern vu0_q func_004784B8(f32);
extern Sound *sound_from_handle(s16);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00478908(Moby *);
extern void func_004EB3C0(Hero *, vu0_q *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);

/* Whether a sound of a kind still plays for a moby. */
static __inline__ s32 is_playing(s32 kind, Moby *moby) {
    s32 result = 0;
    Sound *sound = sound_from_handle(kind);

    if (sound != 0 && moby == sound->f1C) {
        result = sound->f10 != 0;
    }
    return result;
}

/* Gives a vector the z of another. */
static __inline__ void level_with(vu0_q *v, vu0_q other) {
    *v = vu0_copy_z(*v, other);
}

/* Throws a mine from a position: a little random spread on its velocity, its up direction and timer, and off a wall in between. */
void func_0041A4F0(vu0_q *position, Moby *moby, vu0_q *velocity) {
    Hero *hero = 0;
    Vars *vars = moby->vars;
    vu0_q aim;
    vu0_q spread;
    vu0_q away;

    if (vars->fC0 < 10) {
        hero = hero_get_by_index((s16)vars->fC0);
    }
    if (hero == 0) {
        return;
    }
    spread = func_004784B8(1.0f);
    moby->f20 = 1;
    if (!is_playing(3, moby)) {
        vars->fAC = func_004E2EF0(3, 4, moby);
    }
    spread = vu0_resize_at(&spread, func_00472EB8(0.00020000001f, 0.002f));
    vars->f40 = vu0_add_xyz(spread, *velocity);
    if (hero->f2EC != 0 && func_00478908(hero->f2EC) != 0) {
        vu0_q push = hero->f150;

        vars->f40 = vu0_add_xyz(vars->f40, push);
    }
    vars->f80 = 0xDC;
    moby->f10 = *position;
    vars->f82 = hero != 0 && hero->f2F8 != 0 ? -1 : 1;
    func_004EB3C0(hero, &moby->f10, &vars->f60);
    vars->f60 = vu0_resize_at(&vars->f60, 0.00472f);
    aim = hero->f2EF0->f10;
    level_with(&aim, *position);
    if (vars->f200 == 0 && coll_test_line(&aim, position, 0x82, hero->f2EF0, 0) != 0) {
        moby->f10 = D_00239860.f0;
        away = vu0_resize_at(&D_00239860.f20, 0.0038800002f);
        moby->f10 = vu0_add_xyz(moby->f10, away);
        vars->f40 = func_004FF150__pal(vars->f40, D_00239880);
        vars->f40 = vu0_scale_xyz(vars->f40, vu0_const_x(0x3F19999A));
    }
}
