/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x3E];
} Limb;

typedef struct {
    u8 pad0[0x40];
    vu0_q velocity;
    u8 pad50[0x24];
    s32 f74;
    f32 f78;
    f32 f7C;
    s16 pad80;
    s16 f82;
    u8 pad84[0xC];
    f32 f90;
    u8 pad94;
    u8 f95;
    u8 pad96[0xA];
    s32 fA0;
    f32 fA4;
    f32 fA8;
    s32 sound_handle;
    f32 fB0;
    f32 fB4;
    s32 fB8;
    s32 padBC;
    u16 owner_index;
    s16 padC2;
    u8 padC4;
    u8 fC5;
    u8 padC6[0xE];
    f32 damage;
    f32 splash_damage;
    s32 fuse_timer;
    u32 damage_flags;
    u8 padE4[0xC];
    Limb limbs[4];
    u8 f1F0;
    u8 pad1F1[3];
    s32 f1F4;
    s32 f1F8;
    s32 f1FC;
    u8 pad200[0x40];
} MineVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x2A];
    s32 tint_color;
    u8 pad64[3];
    u8 f67;
    u8 pad68[0x28];
    s32 owner;
    u8 pad94[0x18];
    MineVars *pvars;
    u8 padB0[8];
    s32 parent;
    u8 padBC[0x44];
} Moby;

typedef struct {
    s32 id;
    u8 pad4[0x406];
    s16 damage_boost_timer;
    u8 pad40C[0x2257];
    u8 weapons_disabled;
    u8 pad2664[0x80];
    s32 inventory;
    u8 pad26E8[0x808];
    s32 moby;
    u8 pad2EF4[0x1C];
    u16 f2F10;
    u8 pad2F12[0x9E];
    f32 damage_multiplier;
} Hero;

typedef struct {
    s16 indices[64];
} List;

extern List mine_lists[];
extern Moby *moby_array;
extern s32 game_frame_count[1];
extern s32 mine_team_colors[];

extern Moby *moby_spawn_pal(s32, s32);
extern void mem_clear_even_range(void *, u32);
extern s32 func_00513820(Hero *);
extern s32 color_cycle_get(s32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern f32 weapon_level_stat(s32, s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void func_00421C48(MineVars *);
extern void moby_update_bounds(Moby *);

/* The square of the distance of two points. */
static __inline__ f32 distance_squared(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    vu0_q from = *a;
    vu0_q sum = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(*b, from)), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Spawns a mine for a player: its damage and radius come from the player's upgrades. When more than ten mines lie
 * close by, a random one of them is told to go off. */
Moby *mine_spawn(s32 unused, Hero *hero, vu0_q *position, s32 unused2, s32 kind) {
    Moby *moby;
    MineVars *vars;
    Moby *victim;
    s32 nearby;
    s32 pick;
    s32 list;
    s32 i;
    s32 joint;
    s32 color;
    f32 zero;
    s32 *colors;

    moby = moby_spawn_pal(0x1099, 0x240);
    if (moby == NULL) {
        return NULL;
    }
    vars = moby->pvars;
    mem_clear_even_range(vars, 0x240);
    moby->f30 = 0xFF;
    moby->f32 = 0x40;
    moby->f31 = 1;
    moby->state = 0;
    moby->parent = hero->moby;
    vars->f74 = kind;
    vars->f82 = 0;
    vars->f1F4 = 0;
    vars->f1F0 = 0;
    vars->fB8 = 0;
    vars->f95 = 0;
    qzero_f4(&vars->velocity);
    vars->owner_index = hero->f2F10;
    moby->owner = hero->id;
    colors = mine_team_colors;
    color = colors[func_00513820(hero)];
    moby->tint_color = color;
    if (vars->f1FC == 2) {
        color = color_cycle_get(0x80);
        moby->tint_color = color;
    }
    moby->mode_flags = (moby->mode_flags & 0xBFFF) | 0x1010;
    vars->f1F8 = color;
    moby->position = *position;
    vars->f78 = rand_range_pal(1.0471976f * 0.020000001f, 3.1415927f * 0.020000001f);
    vars->f7C = rand_range_pal(1.0471976f * 0.020000001f, 3.1415927f * 0.020000001f);
    zero = 0.0f;
    vars->fA8 = zero;
    vars->fA4 = zero;
    vars->fB4 = zero;
    vars->fB0 = zero;
    vars->f90 = zero;
    vars->fA0 = game_frame_count[0];
    vars->sound_handle = -1;
    vars->fuse_timer = hero->damage_boost_timer;
    if (hero != NULL && hero->weapons_disabled != 0) {
        moby->mode_flags |= 0x41;
    }
    victim = NULL;
    nearby = 0;
    pick = rand_below_pal(10);
    vars->damage_flags = 0;
    vars->damage = 0;
    vars->splash_damage = 0;
    vars->fC5 = 0;
    if (hero != NULL) {
        vars->damage = weapon_get_level_value(hero->inventory, 6, 0, hero->damage_multiplier);
        if (vars->damage == 0.0f) {
            vars->damage = weapon_level_stat(6, 0, 0, 1);
        }
        vars->splash_damage = weapon_get_level_value(hero->inventory, 6, 1, hero->damage_multiplier);
        if (vars->splash_damage == 0.0f) {
            vars->splash_damage = weapon_level_stat(6, 0, 1, 1);
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 3) {
            vars->damage_flags |= 0x800000;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 7) {
            vars->damage_flags |= 0x80;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 8) {
            vars->damage_flags |= 0x40;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 6) {
            vars->damage_flags |= 0x100;
        }
        if (weapon_get_omega_mod(hero->inventory, 6) == 5) {
            vars->damage_flags |= 0x400;
        }
    } else {
        vars->damage = weapon_level_stat(6, 0, 0, 1);
    }
    for (list = 0; list < 10; list++) {
        for (i = 1; i <= mine_lists[list].indices[0]; i++) {
            Moby *other = moby_array + mine_lists[list].indices[i];

            if (other != NULL && other->state != 0xFE && other->state != 0xFD && other->f67 == 0 && other != moby) {
                if (distance_squared(&moby->position, &other->position) < 900.0f) {
                    if (nearby == pick) {
                        victim = other;
                    }
                    nearby++;
                }
            }
        }
    }
    if (nearby > 10 && victim != NULL) {
        victim->pvars->fA0 = -1;
        victim->f30 = 0xFF;
    }
    for (joint = 3; joint < 5; joint++) {
        if ((vars->limbs + joint - 3)->f1 == 0) {
            moby_add_joint_modifier(moby, joint, (vars->limbs + joint - 3));
        }
    }
    func_00421C48(vars);
    moby_update_bounds(moby);
    return moby;
}
