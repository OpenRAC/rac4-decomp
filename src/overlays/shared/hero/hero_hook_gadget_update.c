/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    vu0_q q;
} Point;

typedef struct {
    Moby *owner;
    f32 step_length;
} HookHeadVars;

typedef struct {
    u8 pad0[0x14];
    Moby *f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    Hero *f24;
    s32 f28;
    u8 pad2C[8];
    u8 f34;
    u8 pad35[0xB];
    vu0_q f40;
    vu0_q f50;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    union {
        u16 h;
        u8 b;
    } f34;
    u8 pad36[0x1F];
    u8 f55;
    u8 pad56[0x56];
    void *fAC;
    u8 padB0[0x10];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
};

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x1A0];
    s32 f1A0;
} Pad;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x88];
    vu0_q fA0;
    u8 padB0[0xE0];
    vu0_q f190;
    u8 pad1A0[0x12C];
    f32 f2CC;
    u8 pad2D0[0x2E];
    s16 f2FE;
    u8 pad300[0x70];
    s32 f370;
    u8 pad374[0x140];
    f32 f4B4;
    u8 pad4B8[0x3C];
    s32 f4F4;
    u8 pad4F8[0x148];
    f32 f640;
    u8 pad644[0x1860];
    Moby *f1EA4;
    u8 pad1EA8[0x10];
    s32 f1EB8;
    u8 pad1EBC[0xC];
    s32 f1EC8;
    u8 pad1ECC[4];
    Moby *f1ED0;
    Moby *f1ED4;
    u8 pad1ED8[4];
    s16 f1EDC;
    u8 pad1EDE[0x422];
    s32 f2300;
    u8 pad2304[0xC];
    s32 f2310;
    u8 pad2314[0x2B8];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[4];
    s32 f25DC;
    u8 pad25E0[0x8D];
    u8 f266D;
    u8 pad266E[0x7C6];
    s16 f2E34;
    u8 pad2E36[0x98];
    u8 f2ECE;
    u8 pad2ECF;
    u8 f2ED0;
    u8 pad2ED1[0x2F];
    Pad *f2F00;
};

s32 D_00220E50 = 0;
extern s32 D_00222A98;
extern s32 draw_callbacks;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 func_00512650(Hero *, s32);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern void hero_set_anim(Hero *, s32, s32, f32, s32);
extern s32 func_00525190(Hero *);
extern void hook_glow_draw(void *);
extern void electric_arcs_update(Moby *);
extern void func_L01_003ECB50(void *);
extern Moby *hook_head_spawn(Moby *, f32);
extern void func_L01_00539B70(s32, Moby *, s32, f32, vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length_xyz(vu0_sub_xyz(a, b));
}

/* Whether the hero aims with the gadget. */
static __inline__ s32 is_aiming(Hero *hero) {
    s32 aiming = 0;

    if (hero->f25CC == 1 || hero->f25CC == 29 || hero->f2ECE || hero->f2ED0) {
        aiming = 1;
    }
    return aiming;
}

/* Puts a mark on a target, or on the gadget itself. */
static __inline__ void mark(Hero *hero, Moby *moby, s32 color, f32 size, vu0_q *at) {
    if (hero->f266D) {
        func_L01_00539B70(hero->f14->f4C(hero), moby, color, size, at, 0x24, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

static __inline__ s32 blocked(vu0_q *from, Moby *to) {
    return coll_test_line(from, &to->f10, 2, 0, 0);
}

static __inline__ void copy_basis(Moby *to, Moby *from) {
    to->fC0 = from->fC0;
    to->fD0 = from->fD0;
    to->fE0 = from->fE0;
}

/* The way from one point to another. */
static __inline__ vu0_q between(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

static __inline__ void subtract(vu0_q *out, vu0_q to, vu0_q from) {
    *out = vu0_sub_xyz(to, from);
}

static __inline__ s32 exceeds(f32 value, f32 limit) {
    return value > limit;
}

/* Whether two points are further apart than a distance. */
static __inline__ s32 further(vu0_q a, vu0_q b, f32 limit) {
    return limit < distance(b, a);
}

static __inline__ void change_state(Hero *hero, s32 state, s32 now) {
    hero->f14->f3C(hero, state, now, 0, 1);
}

static __inline__ void stand(Hero *hero) {
    change_state(hero, 0, 0);
    hero_set_anim(hero, func_00512650(hero, 0), 0, 14.0f, 0);
}

/* Updates the hero's hook gadget: it marks targets, throws the hook at a swing or pull target, reels it back and, for a
 * marked target, waits out the blow. The moby's state byte selects the phase. */
void hero_hook_gadget_update(Moby *moby) {
    Vars *vars = moby->fAC;
    Hero *hero;
    HookHeadVars *head;

    if (moby->f20 == 0) {
        hero_find_moby_owner(moby, &vars->f24);
        if (!vars->f34) {
            sound_play_moby(5, 0, moby);
            vars->f34 = 1;
        }
    }
    hero = vars->f24;
    if (hero->f25CC == 1) {
        change_state(hero, 29, 1);
    }
    if (vars == 0) {
        return;
    }
    head = 0;
    if (vars->f14 == 0) {
        vars->f14 = hook_head_spawn(moby, 0.8000001f);
    }
    if (vars->f14) {
        head = vars->f14->fAC;
    }
    if (((u8)is_aiming(hero) || func_00525190(hero) == 2) && hero->f370 >= 2) {
        mark(hero, moby, 0xFF0000FF, 1.0f, 0);
        if (hero->f1ED0 && hero->f1ED0->f31) {
            mark(hero, moby, 0xFFFF0000, 1.4f, &hero->f1ED0->f10);
        }
    }
    moby_joint_world_position(moby, 0, &vars->f40);
    moby_joint_world_position(moby, 1, &vars->f50);
    vars->f50 = vu0_sub_z(vars->f50, vu0_const_x(0x3CA3D70A));
    if ((u32)(moby->f20 - 2) >= 19 && vars->f14) {
        moby_joint_world_position(moby, 0, &vars->f14->f10);
        copy_basis(vars->f14, moby);
        vars->f14->f34.h |= 0x41;
    }
    switch (moby->f20) {
    case 0:
    case 1:
        if (moby->f55 & 2) {
            moby->f20 = 1;
        }
        func_005229E0(hero, 0, 1, 0);
        if (hero->f25CC == 35 || (hero->f25D4 == 15 && hero->f4F4)) {
            if (head) {
                vars->f20 = 0.28f;
                vars->f1C = 1.0f;
                vars->f28 = 0;
                vars->f18 = 0.0f;
                head->step_length = 0.8000001f;
                sound_play_moby(0, 0, moby);
                moby->f20 = 2;
            }
        } else if (hero->f25CC == 43 && head && hero->f1ED4) {
            f32 way = distance(hero->f1ED4->f10, vars->f14->f10);
            s32 ticks;

            if (hero->f2310 <= 29) {
                ticks = 5;
            } else {
                ticks = 7;
            }
            head->step_length = way / (f32)ticks;
            vars->f20 = 0.28f;
            vars->f1C = 1.0f;
            vars->f18 = 0.0f;
            sound_play_moby(0, 0, moby);
            moby->f20 = 9;
        }
        break;
    case 2: {
        Point probe;
        vu0_q way;
        f32 reach;

        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        way = between(vars->f14->f10, hero->f1EA4->f10);
        reach = head->step_length;
        reach += length_xyz(hero->f190);
        if (hero->f25D4 == 15) {
            reach += hero->f4B4;
        } else if ((hero->f25DC == 4 || hero->f25DC == 2) && hero->f2CC > 2.0f) {
            reach = 0.8000001f;
        }
        probe.q = hero->fA0;
        probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
        if (blocked(&probe.q, hero->f1EA4)) {
            if (hero->f2CC > 0.5f) {
                change_state(hero, 6, 1);
            } else {
                stand(hero);
            }
            moby->f20 = 6;
        } else if ((u8)further(hero->f1EA4->f10, vars->f14->f10, reach)) {
            way = vu0_resize_at(&way, reach);
            vars->f14->f10 = vu0_add_xyz(vars->f14->f10, way);
        } else {
            vars->f14->f10 = hero->f1EA4->f10;
            moby->f20 = 3;
        }
        break;
    }
    case 3:
        sound_play_moby(1, 0, moby);
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        vars->f14->f10 = hero->f1EA4->f10;
        moby->f20 = 4;
        break;
    case 4: {
        Point probe;

        moby_joint_world_position(moby, 0, &probe.q);
        probe.q = hero->fA0;
        probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
        if (blocked(&probe.q, hero->f1EA4)) {
            if (hero->f2FE) {
                change_state(hero, 6, 1);
            } else {
                change_state(hero, 0, 1);
            }
            moby->f20 = 6;
            break;
        }
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        vars->f20 *= 0.9f;
        vars->f18 += 0.6981317f;
        if (vars->f20 < 0.16800001f) {
            hero->f4F4 = 0;
            if (vars->f14 && distance(vars->f14->f10, hero->fA0) > 3.5f) {
                if (!(hero->f2F00->f1A0 & hero->f2300)) {
                    hero->f1EC8 = 1;
                    stand(hero);
                    moby->f20 = 6;
                } else {
                    sound_play_moby(2, 0, moby);
                    if (hero->f1EB8) {
                        change_state(hero, 37, 1);
                    } else {
                        change_state(hero, 36, 1);
                    }
                    moby->f20 = 5;
                }
            } else {
                change_state(hero, 0, 1);
                moby->f20 = 6;
            }
        }
        break;
    }
    case 5:
        vars->f14->f10 = hero->f1EA4->f10;
        vars->f20 *= 0.9f;
        vars->f18 += 0.6981317f;
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        if ((u32)(hero->f25CC - 36) >= 2) {
            moby->f20 = 6;
        }
        break;
    case 6:
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        head->step_length = 1.3333334f;
        moby->f20 = 7;
        break;
    case 7: {
        Point probe;
        vu0_q way;
        f32 reach;

        moby_joint_world_position(moby, 0, &probe.q);
        way = vu0_sub_xyz(probe.q, vars->f14->f10);
        reach = head->step_length;
        reach += length_xyz(hero->f190);
        if ((u8)further(probe.q, vars->f14->f10, reach)) {
            vu0_q step = vu0_resize_copy(way, reach);

            vars->f14->f10 = vu0_add_xyz(vars->f14->f10, step);
            callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        } else {
            vars->f14->f10 = probe.q;
            moby->f20 = 1;
        }
        break;
    }
    case 9: {
        vu0_q way;

        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        way = between(vars->f14->f10, hero->f1ED4->f10);
        if (length_xyz(way) > head->step_length) {
            way = vu0_resize_at(&way, head->step_length);
            vars->f14->f10 = vu0_add_xyz(vars->f14->f10, way);
        } else {
            vars->f14->f10 = hero->f1ED4->f10;
            moby->f20 = 11;
            sound_play_moby(1, 0, moby);
        }
        break;
    }
    case 10:
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        moby->f20 = 11;
        break;
    case 11:
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        vars->f20 *= 0.4f;
        vars->f18 += 0.6981317f;
        if (vars->f20 < 0.16800001f) {
            hero->f1EDC = 1;
            moby->f20 = 12;
        }
        break;
    case 12:
        if (hero->f1EA4) {
            Point probe;

            probe.q = hero->fA0;
            probe.q = vu0_add_z(probe.q, vu0_const_x(0x3F000000));
            if (blocked(&probe.q, hero->f1ED4)) {
                if (hero->f2CC > 0.5f) {
                    change_state(hero, 6, 1);
                } else {
                    stand(hero);
                }
                moby->f20 = 13;
                break;
            }
        }
        if (hero->f1ED4) {
            vars->f14->f10 = hero->f1ED4->f10;
        }
        vars->f20 *= 0.4f;
        vars->f18 += 0.6981317f;
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        if (hero->f25CC != 43) {
            moby->f20 = 13;
        }
        break;
    case 13:
        callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        head->step_length = 1.3333334f;
        moby->f20 = 14;
        break;
    case 14: {
        Point probe;
        vu0_q way;

        moby_joint_world_position(moby, 0, &probe.q);
        subtract(&way, probe.q, vars->f14->f10);
        if ((u8)exceeds(distance(vars->f14->f10, probe.q), head->step_length)) {
            way = vu0_resize_at(&way, head->step_length);
            vars->f14->f10 = vu0_add_xyz(vars->f14->f10, way);
            callback_list_append(&D_00222A98, func_L01_003ECB50, moby);
        } else {
            vars->f14->f10 = probe.q;
            moby->f20 = 1;
        }
        if (hero->f25CC == 43 && head) {
            head->step_length = length_xyz(between(vars->f14->f10, hero->f1ED4->f10)) / 10.0f;
            vars->f1C = 1.0f;
            vars->f20 = 0.0f;
            vars->f18 = 0.0f;
            moby->f20 = 9;
        }
        break;
    }
    case 22:
        if (timer_tick(&D_00220E50)) {
            hero->f640 = 1.0f;
            D_00220E50 = 7;
            moby->f20 = 23;
        }
        break;
    case 8:
    case 25:
        break;
    }
    electric_arcs_update(moby);
    if ((moby->f34.b ^ 1) & 1) {
        if (hero && hero->f2E34 == 0) {
            callback_list_append(&draw_callbacks, hook_glow_draw, moby);
        }
    }
}
