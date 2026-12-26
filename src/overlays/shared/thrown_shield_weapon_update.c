/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0_acc.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x4C];
    s32 (*f4C)(Hero *);
} HeroOps;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *ops;
    u8 pad0018[8];
    vu0_q basis[4];
    u8 pad0060[0x2300 - 0x60];
    s32 attack_button;
    u8 pad2304[0x25CC - 0x2304];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 is_local;
    u8 pad266E[0x2E10 - 0x266E];
    s32 f2E10;
    u8 pad2E14[0x2E20 - 0x2E14];
    f32 health;
    u8 pad2E24[0x2EF4 - 0x2E24];
    s32 vehicle;
    u8 pad2EF8[0x2F00 - 0x2EF8];
    s32 pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    u8 pad00[0x40];
    s32 timer;
    Moby *target;
    s32 f48;
    u8 pad4C[4];
    s32 icon;
    Hero *owner;
    u8 pad58[4];
    s32 f5C;
} ShieldWeaponVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x55 - 0x21];
    u8 anim_flags;
    u8 pad56[0xAC - 0x56];
    ShieldWeaponVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
};

typedef struct {
    u8 pad00[0x34];
    f32 from[3];
    f32 way[3];
    u8 pad4C[4];
} Aim;

typedef struct {
    void (*f0)(s32);
} Hook;

extern u8 D_00220645;
extern u8 D_00220648[4];
extern vu0_q D_00220EB0;
vu0_q *D_00220EC0 = &D_00220EB0;
extern u8 draw_callbacks[4];
extern u8 thrown_shield_rumble_pattern[];

extern s32 player_moby_list_full(s32);
extern s32 rumble_start(void *, s32);
extern void rumble_stop_hero(s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 timer_tick(s32 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 pad_buttons_latest(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void hero_equip_item_mobys(Hero *, s32);
extern s32 hero_peek_weapon_event(Hero *, s32, s32, s32);
extern s32 hero_take_weapon_message(Hero *, s32, s32, Aim *);
extern s32 ui_player_widgets_create_level(s32);
extern s32 hero_action_history_has(Hero *, s32, s32);
extern s32 hero_weapon_is_usable(Hero *, s32);
extern Moby *thrown_shield_weapon_find_ground(Moby *, vu0_q);
extern void moby_10a5_glow_update(void *);
extern void thrown_shield_spawn(Moby *, Hero *, vu0_q, vu0_q, f32, s32);

/* Whether nothing stands round a point along a direction. */
static __inline__ s32 is_clear(vu0_q point, const vu0_q *way) {
    s32 clear = 1;
    vu0_q line[2];
    Hook *hook;
    vu0_q reach = vu0_const_x(0x3F800000);

    line[0] = vu0_add_xyz(point, vu0_scale_xyz(*way, reach));
    line[1] = vu0_sub_xyz(point, vu0_scale_xyz(*way, reach));
    hook = class_vtable_get(0x260A, 0, 4);
    if (hook != 0) {
        hook->f0(0);
    }
    if (coll_test_line(&line[0], &line[1], 0x82, 0, 0)) {
        clear = 0;
    }
    if (hook != 0) {
        hook->f0(1);
    }
    return clear;
}

/* Whether the hero has pressed one of the two buttons lately. */
static __inline__ s32 pressed(Hero *hero) {
    s32 r = 0;

    if (hero_action_history_has(hero, 0x2B, 10) || hero_action_history_has(hero, 0x2C, 10)) {
        r = 1;
    }
    return r;
}

/* Whether the weapon is let go. */
static __inline__ s32 let_go(s32 input, u8 pressed) {
    s32 r = 0;

    if (input != 8 || pressed == 0) {
        r = 1;
    }
    return (u8)r;
}

/* Stops the sound that the weapon keeps running. */
static __inline__ void stop(ShieldWeaponVars *vars, s32 owner) {
    if (vars->icon >= 0) {
        rumble_stop_hero(vars->icon, owner);
        vars->icon = -1;
    }
}

/* Updates a hand-held weapon: finds what it aims at, plays its sounds and fires it. */
void thrown_shield_weapon_update(Moby *moby) {
    vu0_q at[1];
    Aim aim;
    vu0_q muzzle[1];
    ShieldWeaponVars *vars = moby->vars;
    Hero *hero;
    Moby *target;

    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->owner);
        vars->icon = -1;
        if (vars->owner != 0) {
            sound_play_moby(0, 0, moby);
        }
    }
    hero = vars->owner;
    moby_joint_world_position(moby, 0, muzzle);
    /* The turned point is not used: only its steps in ACC are left, as on the disc. */
    vu0_turn_held(*D_00220EC0, moby->basis);
    if (moby->anim_flags & 2) {
        moby_set_anim_flags(moby, 1, 3, 0, 0.0f);
    }
    if (hero->state == 0x1D) {
        timer_tick(&hero->f2E10);
    } else {
        hero->f2E10 = 0x28;
    }
    target = 0;
    if (hero->health > 0.0f && hero->state != 0x17 && hero->state != 0x18 && hero->state != 0x19 && hero->state != 0x1A &&
        (hero->is_local == 0 || ui_player_widgets_create_level(hero->ops->f4C(hero)) == 0)) {
        vu0_q xy = vu0_pair_const_q(0, 0);
        vu0_q zw = vu0_pair_const_q(0x3EBD70A4, 0);

        at[0] = vu0_turn4(vu0_join(xy, zw), hero->basis);
        target = thrown_shield_weapon_find_ground(moby, muzzle[0]);
    }
    vars->target = target;
    if (target != 0 && hero->vehicle == 0) {
        callback_list_append(draw_callbacks, moby_10a5_glow_update, moby);
    }
    switch (moby->state) {
    case 0:
        vars->f48 = 1;
        vars->target = 0;
        hero->f2665 = 0;
        moby_set_state(moby, 1, -1);
    case 1: {
        s32 input, clear, recent;

        if (D_00220645 != 0 && hero != 0 && hero->is_local == 0 && hero_peek_weapon_event(hero, 0, 1, 0) == 0 &&
            hero_weapon_is_usable(hero, 0) == 0) {
            D_00220648[3] = 1;
            return;
        }
        input = hero_take_weapon_message(hero, 0, 1, &aim);
        clear = is_clear(muzzle[0], hero->basis);
        recent = pressed(hero);
        if (player_moby_list_full(hero->player_index) || vars->f48 == 0 || clear == 0 || recent) {
            hero->f2665 = 1;
        } else if (hero->is_firing == 0) {
            hero->f2665 = 0;
        }
        if (hero->is_local != 0 && hero->f2665 != 0 && (pad_buttons_latest(hero->pad) & hero->attack_button) && vars->f5C == 0 &&
            hero->is_firing == 0 && hero->state != 0x22) {
            sound_play_moby(3, 0, moby);
            vars->f5C = 1;
        }
        if (!(pad_buttons_latest(hero->pad) & hero->attack_button)) {
            vars->f5C = 0;
        }
        if (input == 8) {
            hero_equip_item_mobys(hero, -1);
        }
        if (hero->is_local != 0 && input == 4) {
            sound_play_moby(1, 0, moby);
        }
        if (input == 8) {
            vu0_q from, way;

            sound_play_moby(2, 0, moby);
            vars->icon = rumble_start(thrown_shield_rumble_pattern, hero->pad);
            from = vu0_load_pair(aim.from[0], aim.from[1]);
            from = vu0_join(from, vu0_load_pair(aim.from[2], 0.0f));
            way = vu0_load_pair(aim.way[0], aim.way[1]);
            way = vu0_join(way, vu0_load_pair(aim.way[2], 0.0f));
            thrown_shield_spawn(moby, hero, from, way, 1.0f, 0);
            moby_set_anim_flags(moby, 2, 2, 0, 0.0f);
            moby->state = 3;
            vars->timer = 0x2D;
        }
        if (let_go(input, hero->is_firing)) {
            stop(vars, hero->pad);
        }
        break;
    }
    case 3:
        if (timer_tick(&vars->timer)) {
            moby->state = 1;
        }
        break;
    }
}
