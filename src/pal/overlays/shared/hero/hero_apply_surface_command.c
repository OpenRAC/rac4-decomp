#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*setState)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x58 - 0x40];
    s32 (*canEnter)(Hero *, s32);
} HeroVtable;

typedef struct {
    u8 pad0[0x12C];
    s32 f12C;
} MobyClass;

typedef struct {
    u8 pad0[0x24];
    MobyClass *def;
} Held;

typedef struct {
    s16 id;
    u8 pad2[0x433 - 0x432];
    u8 f433;
    u8 f434;
    u8 f435;
    u8 f436;
    u8 f437;
    u8 f438;
    u8 f439;
    u8 f43A;
    u8 f43B;
    u8 f43C[4];
} Command;

struct Hero {
    u8 pad0[0x14];
    HeroVtable *vt;
    u8 pad18[0xA8 - 0x18];
    f32 ground;
    u8 padAC[0x158 - 0xAC];
    f32 f158;
    u8 pad15C[0x2C8 - 0x15C];
    f32 z;
    f32 height_above_ground;
    u8 pad2D0[0x2E0 - 0x2D0];
    f32 water_height;
    f32 f2E4;
    u8 pad2E8[0x2F0 - 0x2E8];
    s32 f2F0;
    u8 pad2F4[0x2F8 - 0x2F4];
    s16 f2F8;
    u8 pad2FA[0x2FC - 0x2FA];
    s16 f2FC;
    u8 pad2FE[0x39C - 0x2FE];
    s16 f39C;
    u8 pad39E[0x3AE - 0x39E];
    s16 f3AE;
    u8 pad3B0[0x430 - 0x3B0];
    Command command;
    u8 pad440[0x1D0E - 0x440];
    u8 jump_falling;
    u8 pad1D0F[0x25CC - 0x1D0F];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2661 - 0x25D8];
    u8 is_wading;
    u8 pad2662[0x2672 - 0x2662];
    u8 probes_disabled;
    u8 pad2673[0x26E4 - 0x2673];
    u8 *inventory;
    u8 pad26E8[0x2E14 - 0x26E8];
    f32 f2E14;
    u8 pad2E18[0x2E20 - 0x2E18];
    f32 speed;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Held *held;
    u8 pad2EF4[0x2F24 - 0x2EF4];
    f32 max_health;
};

static inline s32 wants_grab(Hero *hero) {
    s32 result = 0;

    if (hero->command.f43A && hero->state != 0x7E) {
        f32 lift = 0.25f;

        __asm__("" : : : "$2"); /* FAKEMATCH: an empty barrier that ends $v0; without it reorg finds the mask of the test behind it redundant and leaves the slot empty. */
        if (__builtin_fabsf(hero->water_height - (hero->ground + lift)) < 1.0f && 0.0f < hero->water_height - hero->ground && (vu0_load_f(&hero->f158) <= 0.0f || hero->state == 0x7D)) {
            result = 1;
        }
    }
    return result;
}

static inline s32 wants_climb(Hero *hero) {
    s32 result = 0;

    if (hero->command.f436 && hero->state != 0x68 && hero->state != 0x7A) {
        f32 lift = 0.25f;

        __asm__("" : : : "$2"); /* FAKEMATCH: an empty barrier that ends $v0; without it reorg finds the mask of the test behind it redundant and leaves the slot empty. */
        if (__builtin_fabsf(hero->f2E4 - (hero->ground + lift)) < 1.0f && 0.0f < hero->f2E4 - hero->ground + 0.5f && (hero->state != 0x69 || hero->jump_falling) && (vu0_load_f(&hero->f158) <= 0.0f || hero->state == 0x7D)) {
            result = 1;
        }
    }
    return result;
}

static inline s32 wants_vault(Hero *hero) {
    s32 result = 0;

    if (hero->command.f439 && hero->state != 0x7A && hero->state != 0x76) {
        f32 lift = 0.25f;

        __asm__("" : : : "$2"); /* FAKEMATCH: an empty barrier that ends $v0; without it reorg finds the mask of the test behind it redundant and leaves the slot empty. */
        if (__builtin_fabsf(hero->f2E4 - (hero->ground + lift)) < 1.0f && 0.0f < hero->f2E4 - hero->ground && (vu0_load_f(&hero->f158) <= 0.0f || hero->state == 0x7D)) {
            result = 1;
        }
    }
    return result;
}

static inline s32 wants_swim(Hero *hero) {
    s32 result = 0;

    if (hero->command.f433 && hero->state != 0x92 && hero->state != 0x76) {
        f32 lift = 0.25f;

        __asm__("" : : : "$2"); /* FAKEMATCH: an empty barrier that ends $v0; without it reorg finds the mask of the test behind it redundant and leaves the slot empty. */
        if (__builtin_fabsf(hero->f2E4 - (hero->ground + lift)) < 1.0f && 0.0f < hero->f2E4 - hero->ground && (vu0_load_f(&hero->f158) <= 0.0f || hero->state == 0x7D)) {
            result = 1;
        }
    }
    return result;
}

extern void mem_clear_quadword_pairs(void *, s32);
extern s32 weapon_is_owned_ntsc(u8 *, s32);
extern void hero_take_damage(Hero *, f32);

/* Acts on the hero's pending command: sets the command flags and switches to the matching movement state. */
void hero_apply_surface_command(Hero *hero) {
    s32 id = hero->command.id;
    u8 kept = hero->command.f43B;
    s32 steady;

    mem_clear_quadword_pairs(&hero->command, 0x10);
    hero->command.f43B = kept;
    hero->command.id = id;
    hero->is_wading = 0;
    hero->f2F8 = 0;
    if (hero->probes_disabled) {
        return;
    }
    steady = 0;
    if (hero->f2F0 != 0 || (hero->state == 0x7D && hero->height_above_ground < 0.4f)) {
        steady = 1;
    }
    if (id != -1) {
        if ((id == 2 || id == 5 || id == 6) && hero->f3AE == 0) {
            if (hero->f2FC == 0 || hero->height_above_ground < 3.5f) {
                hero->command.f437 = 1;
                weapon_is_owned_ntsc(hero->inventory, 0x12);
                hero->f2F8 = 1;
            }
        }
        if (id == 5 && hero->f39C == 0 && hero->f2FC == 0) {
            if (hero->state_type != 7) {
                hero_take_damage(hero, (s32)hero->max_health / 8);
                hero->f39C = 75;
                hero->vt->setState(hero, 0x90, 1, 0, 1);
            }
        }
        if (id == 0xE) {
            hero->command.f434 = 1;
            hero->f2E14 = 0.2f;
            hero->water_height = hero->z + 0.25f;
        }
        if (id == 0) {
            hero->f2E14 = hero->water_height - hero->z;
            if (hero->f2E14 < 0.85f && 0.25f < hero->f2E14) {
                hero->is_wading = 1;
            }
            hero->command.f434 = 1;
        }
        if (id == 3) {
            hero->command.f436 = 1;
        }
        if (id == 0xB) {
            hero->command.f439 = 1;
        }
        if (id == 0xD) {
            hero->command.f43A = 1;
        }
        if (id == 1) {
            hero->command.f435 = id;
        }
        if (id == 8 || id == 6) {
            hero->command.f438 = 1;
        }
        if (id == 0xC) {
            hero->command.f438 = 1;
        }
        if (id == 4) {
            hero->command.f433 = 1;
        }
        if (hero->command.f435 && steady && (hero->state != 0x38 || hero->jump_falling)) {
            if (hero->speed != 0.0f) {
                hero->vt->setState(hero, 0x38, 1, 0, 1);
            } else if (hero->held->def->f12C) {
                hero->vt->setState(hero, 0x7B, 1, 0, 1);
            } else {
                hero->vt->setState(hero, 0x39, 1, 0, 1);
            }
            return;
        }
        if ((u8)wants_grab(hero)) {
            if (hero->vt->canEnter(hero, 0x7E)) {
                hero->vt->setState(hero, 0x7E, 1, 0, 1);
            } else {
                hero->vt->setState(hero, 0x76, 0, 0, 0);
            }
            return;
        }
        if ((u8)wants_climb(hero)) {
            if (hero->speed == 0.0f) {
                hero->vt->setState(hero, 0x7A, 1, 0, 1);
            } else {
                hero->vt->setState(hero, 0x68, 1, 0, 1);
            }
            return;
        }
        if ((u8)wants_vault(hero)) {
            hero->vt->setState(hero, 0x7A, 1, 0, 1);
            return;
        }
    }
    if ((u8)wants_swim(hero)) {
        if (hero->speed != 0.0f) {
            hero->vt->setState(hero, 0x92, 1, 0, 1);
        } else if (hero->held->def->f12C) {
            hero->vt->setState(hero, 0x7B, 1, 0, 1);
        } else {
            hero->vt->setState(hero, 0x39, 1, 0, 1);
        }
    }
}
