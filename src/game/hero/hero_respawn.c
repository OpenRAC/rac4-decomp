#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    void *(*x4C)(Player *);
} PVt;

typedef struct {
    u8 pad0[0x23];
    u8 x23;
    u8 pad24[0x34 - 0x24];
    u16 x34;
    u16 x36;
} Moby;

typedef struct {
    u8 pad0[0x44];
    f32 x44;
} Cam;

typedef struct {
    u8 pad0[4];
    Cam *x4;
} CamRef;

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
} Game;

struct Player {
    u8 pad0[0x14];
    PVt *x14;
    u8 pad18[0x100 - 0x18];
    s32 x100;
    s32 x104;
    f32 x108;
    u8 pad10C[0x408 - 0x10C];
    s16 x408;
    s16 x40A;
    u8 pad40C[0x414 - 0x40C];
    s16 x414;
    s16 x416;
    u8 pad418[0x422 - 0x418];
    s16 x422;
    u8 pad424[0x2662 - 0x424];
    u8 x2662;
    u8 pad2663[0x266D - 0x2663];
    u8 x266D;
    u8 x266E;
    u8 pad266F[0x26E0 - 0x266F];
    s32 x26E0;
    void *x26E4;
    u8 pad26E8[0x2DF0 - 0x26E8];
    s32 x2DF0;
    u8 pad2DF4[0x2E20 - 0x2DF4];
    f32 x2E20;
    u8 pad2E24[0x2E34 - 0x2E24];
    s16 x2E34;
    u8 pad2E36[0x2ED5 - 0x2E36];
    s8 x2ED5;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *x2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 x2F10;
    s32 x2F14;
    u8 pad2F18[0x2F24 - 0x2F18];
    f32 x2F24;
    CamRef *x2F28;
    u8 pad2F2C[0x2F70 - 0x2F2C];
    u8 x2F70[0x10];
    u8 x2F80[0x10];
    u8 pad2F90[0x2FB0 - 0x2F90];
    f32 x2FB0;
    s32 x2FB4;
    u8 pad2FB8[0x2FC0 - 0x2FB8];
    f32 x2FC0;
};

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Game *match_rules;
extern u8 *match_setup_l00;

extern void func_0051A790(Player *);
extern Anim *func_00476690(Moby *);
extern u8 *func_0046B4E0(Player *);
extern void hero_teleport(Player *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void hero_call_hoverbike(Player *);
extern void hero_play_sound(Player *, s32, s32);
extern void moby_clear_tint(Moby *, s32);
extern void hero_reset_inventory(Player *);
extern void func_00525EE0(Player *, s32);
extern s32 func_00525E30(Player *);
extern void weapon_give(void *, s32, s32, s32, s32);
extern s32 func_00522868(Player *, s32);
extern void func_004A7CB8(void *, s32, s32);
extern void hero_get_spawn_point(Player *, u8 *, u8 *, s32);
extern s32 func_00497A90(void *);
extern void func_00496E18(void *);

/* Clears two hero flags and the moby's top flag bit, then releases the hero's attachment and
   restores the motion factors. */
static inline void reset_state(Player *p) {
    p->x2662 = 0;
    p->x2EF0->x34 &= 0x7FFF;
    p->x266E = 0;
    func_0051A790(p);
}

/* Puts the hero back at a spawn point: restores health, state and items, moves him there and
   plays the spawn sound. The single-player and multiplayer paths differ. */
void hero_respawn(Player *hero) {
    u8 b[0x10];
    u8 a[0x10];
    Anim *anim;
    CamRef *camera_ref;
    Cam *cam;
    u8 *r;
    s32 item;

    if (is_online_game == 0) {
        f32 f;
        hero->x2662 = 0;
        hero->x2ED5 = -1;
        hero->x2EF0->x34 &= 0x7FFF;
        hero->x266E = 0;
        func_0051A790(hero);
        f = hero->x2F24;
        camera_ref = hero->x2F28;
        hero->x2DF0 = 0;
        hero->x2E20 = f;
        if (camera_ref != 0 && (cam = camera_ref->x4) != 0) {
            if (hero->x266D != 0) {
                cam->x44 = f;
            } else if (cam->x44 == 0.0f) {
                cam->x44 = f;
            }
        }
        anim = func_00476690(hero->x2EF0);
        if (anim != 0) {
            anim->x3C = 1;
        }
        if (hero->x266D == 0) {
            goto tail;
        }
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            r = func_0046B4E0(hero);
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
    hero->x414 = 0;
    if ((f32)hero->x416 > 0.0f) {
        hero->x2FC0 = 1.0f;
        moby_clear_tint(hero->x2EF0, 0);
    }
    hero->x416 = 0;
    hero->x408 = 0;
    hero->x2FB4 = 0;
    hero->x40A = 0;
    hero->x2ED5 = -1;
    hero->x2FB0 = 1.0f;
    hero_reset_inventory(hero);
    if (match_rules->x21 != 0) {
        func_00525EE0(hero, 3);
    } else {
        item = func_00525E30(hero);
        weapon_give(hero->x26E4, item, 0, 0, 0);
        func_00522868(hero, item);
        if (hero->x266D != 0) {
            func_004A7CB8(hero->x14->x4C(hero), item, -1);
        }
        if (is_online_game != 1 || (match_rules->x9 != 0 && match_rules->x2A == is_online_game)) {
            weapon_give(hero->x26E4, 0xD, 0, 0, 0);
            if (hero->x266D != 0) {
                func_004A7CB8(hero->x14->x4C(hero), 0xD, -1);
            }
        }
    }
    if (match_rules->x1F != 0) {
        weapon_give(hero->x26E4, 0x11, 0, 0, 0);
    }
    weapon_give(hero->x26E4, 0x12, 0, 0, 0);
    weapon_give(hero->x26E4, 0xE, 0, 0, 0);
    reset_state(hero);
    *(s32 *)((u8 *)hero + 0x2DF0) = 0;
    *(f32 *)((u8 *)hero + 0x2E20) = 50.0f;
    if (is_online_game == 1) {
        hero->x422 = 120;
    }
    camera_ref = hero->x2F28;
    if (camera_ref != 0 && (cam = camera_ref->x4) != 0) {
        if (hero->x266D != 0 || cam->x44 == 0.0f) {
            cam->x44 = hero->x2E20;
        }
    }
    hero->x26E0 = 0;
    anim = func_00476690(hero->x2EF0);
    if (anim != 0) {
        anim->x3C = 1;
    }
    hero_get_spawn_point(hero, a, b, 0);
    if (hero->x266D == 0) {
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
    func_00496E18(hero->x14->x4C(hero));
tail:
    if (is_online_game == 1 && match_rules->x32 != 0) {
        (match_setup_l00 + hero->x2F10)[0xFA] = 0;
        hero->x2F24 = 50.0f;
        hero->x2FB0 = 1.0f;
        hero->x2F14 = 0;
        hero->x40A = 0;
        hero->x2EF0->x23 = 0x80;
        hero->x2EF0->x34 &= 0xDFFF;
        hero->x2EF0->x36 &= 0xFFF7;
    }
}
