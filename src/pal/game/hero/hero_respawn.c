#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    void *(*get_player_index)(Player *);
} HeroMethods;

typedef struct {
    u8 pad0[0x23];
    u8 alpha;
    u8 pad24[0x34 - 0x24];
    u16 mode_flags;
    u16 x36;
} Moby;

typedef struct {
    u8 pad0[0x44];
    f32 x44;
} Cam;

typedef struct {
    u8 pad0[4];
    Cam *camera;
} CameraRef;

typedef struct {
    u8 pad0[0x3C];
    u8 x3C;
} Anim;

typedef struct {
    u8 pad0[9];
    s8 x9;
    u8 padA[0x1F - 0xA];
    s8 x1F;
    u8 pad20;
    s8 x21;
    u8 pad22[0x2A - 0x22];
    u8 x2A;
    u8 pad2B[0x32 - 0x2B];
    u8 x32;
} MatchRules;

struct Player {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x100 - 0x18];
    s32 x100;
    s32 x104;
    f32 x108;
    u8 pad10C[0x408 - 0x10C];
    s16 shield_timer;
    s16 damage_boost_timer;
    u8 pad40C[0x414 - 0x40C];
    s16 poison_timer;
    s16 slow_timer;
    u8 pad418[0x422 - 0x418];
    s16 hit_immunity_timer;
    u8 pad424[0x2662 - 0x424];
    u8 x2662;
    u8 pad2663[0x266D - 0x2663];
    u8 is_local;
    u8 x266E;
    u8 pad266F[0x26E0 - 0x266F];
    s32 beam_hit_time;
    void *inventory;
    u8 pad26E8[0x2DF0 - 0x26E8];
    s32 x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 health;
    u8 pad2E24[0x2E34 - 0x2E24];
    s16 x2E34;
    u8 pad2E36[0x2ED5 - 0x2E36];
    s8 attacker_team;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 max_health;
    CameraRef *net_player;
    u8 pad2F2C[0x2F70 - 0x2F2C];
    u8 x2F70[0x10];
    u8 x2F80[0x10];
    u8 pad2F90[0x2FB0 - 0x2F90];
    f32 damage_multiplier;
    s32 x2FB4;
    u8 pad2FB8[0x2FC0 - 0x2FB8];
    f32 speed_scale;
};

extern s32 is_online_game;
extern s32 D_0021EE58;
extern MatchRules *match_rules;
extern u8 *D_L00_0021E070;

extern void hero_release_attachment(Player *);
extern Anim *moby_get_damage_vars_pal(Moby *);
extern u8 *respawn_point_get(Player *);
extern void hero_teleport(Player *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void hero_call_hoverbike(Player *);
extern void hero_play_sound(Player *, s32, s32);
extern void moby_clear_tint_pal(Moby *, s32);
extern void hero_reset_inventory(Player *);
extern void hero_give_random_weapons(Player *, s32);
extern s32 weapon_get_first_allowed(Player *);
extern void weapon_give(void *, s32, s32, s32, s32);
extern s32 hero_equip_weapon_slot(Player *, s32);
extern void recent_weapons_try_add(void *, s32, s32);
extern void hero_get_spawn_point(Player *, u8 *, u8 *, s32);
extern s32 map_selection_is_active_forward(void *);
extern void map_selection_cancel_forward(void *);

static inline void reset_state(Player *p) {
    p->x2662 = 0;
    p->moby->mode_flags &= 0x7FFF;
    p->x266E = 0;
    hero_release_attachment(p);
}

/* Puts the hero back at a spawn point: restores health, state and items, moves him there and
   plays the spawn sound. The single-player and multiplayer paths differ. */
void hero_respawn(Player *hero) {
    u8 b[0x10];
    u8 a[0x10];
    Anim *anim;
    CameraRef *camera_ref;
    Cam *cam;
    u8 *r;
    s32 item;

    if (is_online_game == 0) {
        f32 f;
        hero->x2662 = 0;
        hero->attacker_team = -1;
        hero->moby->mode_flags &= 0x7FFF;
        hero->x266E = 0;
        hero_release_attachment(hero);
        f = hero->max_health;
        camera_ref = hero->net_player;
        hero->x2DF0 = 0;
        hero->health = f;
        if (camera_ref != 0 && (cam = camera_ref->camera) != 0) {
            if (hero->is_local != 0) {
                cam->x44 = f;
            } else if (cam->x44 == 0.0f) {
                cam->x44 = f;
            }
        }
        anim = moby_get_damage_vars_pal(hero->moby);
        if (anim != 0) {
            anim->x3C = 1;
        }
        if (hero->is_local == 0) {
            goto tail;
        }
        if (is_online_game == 0 && D_0021EE58 == 1) {
            r = respawn_point_get(hero);
            if (r != 0) {
                hero_teleport(hero, r, r + 0x10, 0, 1, 1, 1, 1);
            } else {
                hero_teleport(hero, hero->x2F70, hero->x2F80, 0, 1, 1, 1, 1);
            }
            hero_call_hoverbike(hero);
        } else {
            hero_teleport(hero, hero->x2F70, hero->x2F80, 0, 1, 1, 1, 1);
        }
        hero->x100 = 0;
        hero->x104 = 0;
        hero->x2E34 = 1;
        hero->x108 = 1.0f;
        hero_play_sound(hero, 0x1A, 0x10);
        goto tail;
    }
    hero->poison_timer = 0;
    if ((f32)hero->slow_timer > 0.0f) {
        hero->speed_scale = 1.0f;
        moby_clear_tint_pal(hero->moby, 0);
    }
    hero->slow_timer = 0;
    hero->shield_timer = 0;
    hero->x2FB4 = 0;
    hero->damage_boost_timer = 0;
    hero->attacker_team = -1;
    hero->damage_multiplier = 1.0f;
    hero_reset_inventory(hero);
    if (match_rules->x21 != 0) {
        hero_give_random_weapons(hero, 3);
    } else {
        item = weapon_get_first_allowed(hero);
        weapon_give(hero->inventory, item, 0, 0, 0);
        hero_equip_weapon_slot(hero, item);
        if (hero->is_local != 0) {
            recent_weapons_try_add(hero->methods->get_player_index(hero), item, -1);
        }
        if (is_online_game != 1 || (match_rules->x9 != 0 && match_rules->x2A == is_online_game)) {
            weapon_give(hero->inventory, 0xD, 0, 0, 0);
            if (hero->is_local != 0) {
                recent_weapons_try_add(hero->methods->get_player_index(hero), 0xD, -1);
            }
        }
    }
    if (match_rules->x1F != 0) {
        weapon_give(hero->inventory, 0x11, 0, 0, 0);
    }
    weapon_give(hero->inventory, 0x12, 0, 0, 0);
    weapon_give(hero->inventory, 0xE, 0, 0, 0);
    reset_state(hero);
    *(s32 *)((u8 *)hero + 0x2DF0) = 0;
    *(f32 *)((u8 *)hero + 0x2E20) = 50.0f;
    if (is_online_game == 1) {
        hero->hit_immunity_timer = 100;
    }
    camera_ref = hero->net_player;
    if (camera_ref != 0 && (cam = camera_ref->camera) != 0) {
        if (hero->is_local != 0 || cam->x44 == 0.0f) {
            cam->x44 = hero->health;
        }
    }
    hero->beam_hit_time = 0;
    anim = moby_get_damage_vars_pal(hero->moby);
    if (anim != 0) {
        anim->x3C = 1;
    }
    hero_get_spawn_point(hero, a, b, 0);
    if (hero->is_local == 0) {
        goto tail;
    }
    hero_play_sound(hero, 0x1A, 0x10);
    hero_teleport(hero, a, b, 0, 1, 1, 1, 1);
    *(s16 *)((u8 *)hero + 0x2E34) = 1;
    *(f32 *)((u8 *)hero + 0x108) = 2.0f;
    *(s32 *)((u8 *)hero + 0x100) = 0;
    *(s32 *)((u8 *)hero + 0x104) = 0;
    if (is_online_game != 1) {
        return;
    }
    if (map_selection_is_active_forward(hero->methods->get_player_index(hero)) != 0) {
        map_selection_cancel_forward(hero->methods->get_player_index(hero));
    }
tail:
    if (is_online_game == 1 && match_rules->x32 != 0) {
        (D_L00_0021E070 + hero->player_index)[0xFA] = 0;
        hero->max_health = 50.0f;
        hero->damage_multiplier = 1.0f;
        hero->team = 0;
        hero->damage_boost_timer = 0;
        hero->moby->alpha = 0x80;
        hero->moby->mode_flags &= 0xDFFF;
        hero->moby->x36 &= 0xFFF7;
    }
}
