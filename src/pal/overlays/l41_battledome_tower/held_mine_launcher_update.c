/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[3];
    u8 *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31[0x3F];
    f32 scale;
    u8 pad74[0x28];
    s32 f9C;
    u8 padA0[0xC];
    u8 *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x11];
    u8 *methods;
    u8 pad18[8];
    vu0_q basis[4];
    u8 pad60[0x40];
    vu0_q position;
} Hero;

typedef struct {
    vu0_q f0;
    vu0_q hand_position;
    Moby *held_mine;
    s16 f24;
    u8 f26;
    u8 respawn_timer;
    s32 f28;
    Hero *owner_hero;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E];
    u8 f26;
    u8 pad27[0xB];
    u16 f32;
    f32 f34;
    u8 pad38[0x18];
} AnimEvent;

typedef struct {
    u8 pad0[0x210];
    u16 f210[8][9];
} Counts;

typedef struct {
    s16 indices[64];
} List;

extern Counts match_player_stats;
extern List mine_launcher_player_lists[];
extern vu0_q held_mine_launcher_mine_offset;
extern vu0_q held_mine_launcher_hero_offset;
extern vu0_q held_mine_launcher_mine_offset_state_three;
vu0_q *held_mine_launcher_mine_offset_ptr = &held_mine_launcher_mine_offset;
vu0_q *held_mine_launcher_hero_offset_ptr = &held_mine_launcher_hero_offset;
vu0_q *held_mine_launcher_mine_offset_state_three_ptr = &held_mine_launcher_mine_offset_state_three;

extern void hero_find_moby_owner(Moby *, Hero **);
extern s32 hero_take_weapon_message(Hero *, s32, s32, AnimEvent *);
extern Moby *mine_find_by_id(u32, u32);
extern s32 timer_tick_byte(u8 *);
extern void hero_equip_item_mobys(Hero *, s32);
extern s32 weapon_get_stat_column(u32);
extern s32 hero_play_sound(Hero *, s32, s32);
extern void throw_solve_velocity(Hero *, void *, Vars *, f32, f32, s32, f32, f32, s32);
extern s32 hero_weapon_use_ammo(Hero *, s32, s32);
extern void mine_throw(vu0_q *, Moby *, vu0_q *);
extern void moby_index_list_add(Moby *, short *, short);
extern void moby_delete_pal(Moby *);
extern s32 timer_tick_short(s16 *);
extern s32 hero_current_weapon_has_ammo(Hero *);
extern Moby *mine_spawn(Moby *, Hero *, vu0_q *, vu0_q *, s32, u32);

#define H8(o) (*(u8 *)((u8 *)hero + (o)))
#define H32(o) (*(s32 *)((u8 *)hero + (o)))

/* Adds a step to a place in memory. */
static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Per-tick update of the held mine launcher: keeps a mine in the player's hand, launches it when the player fires,
 * follows the player's state and animation events and removes the held mine when the weapon is put away. */
void held_mine_launcher_update(Moby *moby) {
    vu0_q offset[1];
    AnimEvent anim;
    Vars *vars;
    Hero *hero;
    s32 action;

    if (moby == 0) {
        return;
    }
    vars = (Vars *)moby->pvars;
    if (moby->state == 0) {
        hero_find_moby_owner(moby, &vars->owner_hero);
    }
    hero = vars->owner_hero;
    if (hero == 0) {
        return;
    }
    vars->hand_position = *(vu0_q *)((u8 *)hero + 0x750);
    add_to(&vars->hand_position, moby->state == 3 ? vu0_turn(*held_mine_launcher_mine_offset_state_three_ptr, moby->basis) : vu0_turn(*held_mine_launcher_mine_offset_ptr, moby->basis));
    offset[0] = vu0_turn4(*held_mine_launcher_hero_offset_ptr, hero->basis);
    vars->f0 = offset[0];
    add_to(&vars->f0, hero->position);
    if (vars->held_mine != 0) {
        if (moby->state == 3) {
            vars->held_mine->scale += *(f32 *)(vars->held_mine->class_data + 0x24) * 0.05f;
        } else {
            vars->held_mine->scale = *(f32 *)(vars->held_mine->class_data + 0x24) * 0.3f;
        }
        vars->held_mine->f9C = 0;
    }
    if (vars->held_mine == 0 || vars->held_mine->state == 0xFE || vars->held_mine->state == 0xFD) {
        vars->held_mine = 0;
    }
    action = hero_take_weapon_message(hero, 0, 1, &anim);
    if (action == 8) {
        vars->respawn_timer = 0x11;
        vars->f28 = anim.f32;
        if (0.0f <= anim.f34) {
            Moby *shot = mine_find_by_id(anim.f26, (s32)anim.f34);
            if (shot != 0) {
                *(s32 *)(shot->pvars + 0xA0) = -1;
                shot->f30 = 0xFF;
            }
        }
    }
    timer_tick_byte(&vars->f26);
    if (timer_tick_byte(&vars->respawn_timer) != 0) {
        H8(0x2665) = 0;
    }
    if (H32(0x25CC) == 1) {
        (*(void (**)(Hero *, s32, s32, s32, s32))(hero->methods + 0x3C))(hero, 0x1D, 1, 0, 1);
    }
    if (H32(0x25CC) == 0x1D && action == 8) {
        hero_equip_item_mobys(hero, -1);
        H8(0x2665) = 1;
        match_player_stats.f210[H32(0x2F10)][weapon_get_stat_column(6)]++;
    }
    if ((H8(0x265A) != 0 && H32(0x38C) == 4) || (H32(0x25CC) == 0x22 && H32(0x370) == 4)) {
        moby->state = 3;
    }
    if (vars->f26 == 0) {
        if ((H32(0x25CC) != 0x22 && H8(0x265A) != 0 && H32(0x38C) == 0xe) || (H32(0x25CC) == 0x22 && H32(0x370) == 0xd) ||
            (moby->state == 3 && H8(0x265A) == 0 && H32(0x25CC) != 0x22)) {
            hero_play_sound(hero, 0x10, 0);
            moby->state = 4;
        }
    }
    if (vars->held_mine != 0 && H8(0x2664) == 0) {
        throw_solve_velocity(hero, vars->held_mine->pvars + 0x40, vars, 1.5f, 7.0f, 0, 0.120000005f, 0.00472f, 0);
    }
    if (hero != 0 && H32(0x2314) == 3) {
        moby->state = 7;
    }
    switch (moby->state) {
    case 0:
        vars->held_mine = 0;
        vars->f24 = 6;
        if (*((u8 *)moby + 0x55) & 2) {
            moby->state = 2;
        } else {
            moby->state = 1;
        }
    case 1:
        if (*((u8 *)moby + 0x55) & 2) {
            moby->state = 2;
        }
        break;
    case 3:
        if (H8(0x2ECF) == 0) {
            break;
        }
        H8(0x2ECF) = 0;
        {
            vu0_q target = *(vu0_q *)((u8 *)hero + 0x24D0);

            if (vec_x(target) != 0.0f) {
                vars->hand_position = target;
                vars->held_mine->position = *(vu0_q *)((u8 *)hero + 0x24D0);
            }
        }
        moby->state = 4;
    case 4:
        if (vars->held_mine != 0) {
            u8 *shot;
            hero_weapon_use_ammo(hero, 6, 1);
            shot = vars->held_mine->pvars;
            *(u16 *)(shot + 0xC2) = vars->f28;
            mine_throw(&vars->hand_position, vars->held_mine, (vu0_q *)(shot + 0x40));
            vars->held_mine->scale = *(f32 *)(vars->held_mine->class_data + 0x24);
            vars->held_mine->f9C = 1;
            vars->f26 = 6;
            moby_index_list_add(vars->held_mine, mine_launcher_player_lists[H32(0x2F10)].indices, 0x3F);
            vars->held_mine = 0;
            vars->f24 = 8;
            moby->state = 5;
        }
        break;
    case 5:
        if (vars->respawn_timer == 0) {
            H8(0x2665) = 0;
            moby->state = 2;
        }
        break;
    case 6:
        moby->state = 7;
        break;
    case 7:
        if (vars->held_mine != 0) {
            moby_delete_pal(vars->held_mine);
            vars->held_mine = 0;
        }
        break;
    }
    timer_tick_short(&vars->f24);
    if (vars->held_mine != 0) {
        vars->held_mine->position = vars->hand_position;
    } else if (vars->f24 == 0) {
        if (hero_current_weapon_has_ammo(hero) != 0) {
            vu0_q v = 0;

            vars->held_mine = mine_spawn(moby, hero, &vars->hand_position, &v, anim.f4, 0xFFFFFFFF);
        }
    }
}
