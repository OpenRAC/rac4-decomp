/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef union {
    vu0_q q[11];
    struct {
        u8 pad0[0x28];
        u8 f28;
        u8 pad29[0x2E - 0x29];
        s8 f2E;
    } f;
} Item;

typedef struct {
    u8 pad0[0x22F8];
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[5];
    u8 f19;
    u8 pad1A[6];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[0x24];
} Hand;

struct Hero {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x3EC - 0x3BC];
    f32 fire_cooldown;
    u8 pad3F0[0x658 - 0x3F0];
    f32 f658;
    u8 pad65C[0x1D44 - 0x65C];
    s32 f1D44;
    u8 pad1D48[0x1D9C - 0x1D48];
    u8 f1D9C;
    u8 pad1D9D[0x2309 - 0x1D9D];
    u8 f2309;
    u8 pad230A[0x2310 - 0x230A];
    s32 f2310;
    u8 pad2314[0x25CC - 0x2314];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x265A - 0x25D8];
    u8 f265A;
    u8 pad265B[0x2664 - 0x265B];
    u8 f2664;
    u8 f2665;
    u8 f2666;
    u8 pad2667[0x266D - 0x2667];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2E34 - 0x2E24];
    s16 f2E34;
    u8 pad2E36[0x2EE0 - 0x2E36];
    s32 f2EE0;
    u8 pad2EE4[0x2EF0 - 0x2EE4];
    void *own_moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player;
};

typedef struct {
    u8 pad0[0xB4];
    s32 fB4[89];
    s32 f218[34];
} Stats;

extern Stats hero_stats[];
extern s32 game_frame_count;
extern f32 D_0021DE04;
extern s32 is_multiplayer;
extern Item *weapon_def_get(s32, s32);
extern s32 weapon_has_ammo(u8 *, s32);
extern s32 func_0048F808(void *);
extern void func_00522928(Hero *, u8, s32, s16, s32, void *);
extern s32 func_L00_006CB920(Hero *, s32);
extern void func_L00_006FF458(u8 *, u8);
extern s32 func_L00_00606718(void *);
extern s32 func_L00_006CE468(Hero *);
extern s32 func_L00_006CE3C0(Hero *, s32, s32);
extern s32 sound_play_class_on_moby(s32, s32, void *, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 alpha_mod_installed_count(u8 *, s32, s32);
extern f32 func_00548580(s32);
extern s32 func_0054A7E0(u8 *, s32);
extern void func_L00_006FFE18(u8 *, s32, s32);

/* Returns a pseudo-random number between -1 and 1 from a seed. */
static inline f32 noise(s32 seed) {
    s32 h = seed ^ (seed << 13);

    return 1.0f - (f32)((h * (h * h * 0x3D73 + 0xC0AE5) + 0x5208DD0D) & 0x7FFFFFFF) * 9.31322575e-10f;
}

/* A time in whole frames, rounded up or down at random. */
static inline f32 whole_frames(f32 time) {
    f32 count = time / D_0021DE04;
    s32 frames = count;

    if (fabs_asm(noise(game_frame_count)) < count - frames) {
        frames++;
    }
    return frames * D_0021DE04;
}

/* Returns the record of one of the hero's hands; records are 0x50 bytes apart. */
static inline Hand *hand_of(Hero *hero, s32 hand) {
    return (Hand *)((u8 *)hero + hand * 0x50);
}

/* Fires the item in hand 0 of a hero when its button is down: starts and stops its use, clicks when it is empty, and sets the time to the next shot. */
void hero_weapon_fire_update(Hero *hero, s32 hand) {
    s32 id = hand_of(hero, hand)->f28;
    Item item;
    s32 pressed;
    s32 blocked;

    if (hand != 0) {
        return;
    }
    item = *weapon_def_get(id, 0);
    pressed = 0;
    blocked = 0;
    if (id != 13 && (hand != 0 || id == 14 || id == 1 || id == 15 || hero->f3BA != 0 || hero->f2310 < 5)) {
        return;
    }
    if (hero->f2664 != 0 || (hero->f2665 != 0 && weapon_has_ammo(hero->inventory, id)) || hero->f2666 != 0 || hero->state_type == 0x14 || hero->state == 0x66 || hero->state == 0x64 || hero->f2E34 != 0) {
        blocked = 1;
    }
    if (blocked == 0 && (func_0048F808(hero->pad) & hand_of(hero, hand)->f10)) {
        pressed = 1;
        if (weapon_has_ammo(hero->inventory, id) || item.f.f28 == 0) {
            if (hand_of(hero, hand)->f8 == 0) {
                hand_of(hero, hand)->f8 = 1;
                func_00522928(hero, 1, -1, -1, 0, 0);
            }
        } else if (hand_of(hero, hand)->f8 == 1) {
            hand_of(hero, hand)->f8 = 0;
            func_00522928(hero, 2, -1, -1, 0, 0);
        }
    } else if (hand_of(hero, hand)->f8 == 1 || func_L00_006CB920(hero, 0)) {
        hand_of(hero, hand)->f8 = 0;
        func_00522928(hero, 2, -1, -1, 0, 0);
        func_L00_006FF458(hero->inventory, hero->player);
    }
    if (blocked != 0) {
        return;
    }
    if (hand_of(hero, hand)->f20 < 0x17) {
        return;
    }
    if ((func_L00_00606718(hero->pad) & hand_of(hero, hand)->f10) && !(item.f.f2E == 0 && func_L00_006CE468(hero)) && !func_L00_006CE3C0(hero, id, 1) && item.f.f28 != 0) {
        if (is_multiplayer == 1) {
            sound_play_class_on_moby(0x39, 0, hero->own_moby, 0x251C);
        } else {
            sound_play_moby(0x28, 0, hero->own_moby);
        }
        return;
    }
    if (hero->fire_cooldown != 0.0f) {
        return;
    }
    if (hero->state == 14 && hero->f658 > 25.0f && hero->f658 < 35.0f) {
        return;
    }
    if (hero->state == 11 && hero->f1D44 == -1 && hero->f658 > 10.0f && hero->f658 < 20.0f) {
        return;
    }
    if (pressed == 0) {
        return;
    }
    if (item.f.f2E != 0 || ((hero->state_type == 0 || hero->state_type == 1 || hero->state_type == 12 || hero->state_type == 5 || hero->state_type == 15 || (hero->state_type == 4 && hero->f1D9C != 0)) && hero->f265A == 0) || (hero->state == 0x22 && hero->f658 > 20.0f)) {
        if (hero->f2EE0 == 0 && hero->state_type != 0x19 && ((item.f.f2E == 0 && func_L00_006CE468(hero)) || func_L00_006CE3C0(hero, id, 1) || item.f.f28 == 0)) {
            if (hero->f266D != 0 && hero->health > 0.0f) {
                s32 bonus;

                func_00522928(hero, 8, -1, -1, 0, 0);
                bonus = alpha_mod_installed_count(hero->inventory, id, 1);
                if (id == 9) {
                    hero->fire_cooldown = func_00548580(7);
                } else {
                    hero->fire_cooldown = func_00548580(id);
                }
                if (bonus != 0) {
                    if (id == 2) {
                        hero->fire_cooldown = whole_frames(hero->fire_cooldown - hero->fire_cooldown / 20.0f * bonus);
                    } else {
                        hero->fire_cooldown -= hero->fire_cooldown / 20.0f * bonus;
                    }
                }
                if (is_multiplayer != 1) {
                    if (hero->player < 2) {
                        hero_stats[hero->player].fB4[id]++;
                    }
                    if (func_0054A7E0(hero->inventory, id)) {
                        s32 mod = func_0054A7E0(hero->inventory, id);

                        if (hero->player < 2) {
                            hero_stats[hero->player].f218[mod]++;
                        }
                    }
                }
            }
            if (item.f.f2E == 0) {
                hero->f2309 = 0x14;
            }
        }
        func_L00_006FFE18(hero->inventory, id, game_frame_count);
    }
}
