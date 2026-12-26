/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0000[0x26E4];
    s32 id;
} Hero;

typedef struct {
    u8 pad00[0x34];
    Hero *hero;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
    u8 padB0[0xC];
    u16 class_id;
} Moby;

typedef struct {
    vu0_q velocity;
    Moby *owner;
    s32 flags;
    u8 kind;
    u8 level;
    s16 class_id;
    f32 amount;
    s32 count;
} Damage;

typedef struct {
    u8 pad00[0x2F];
    u8 level;
} Item;

extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Item *weapon_def_get(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);

/* Fills in the damage that a hero's moby deals with weapon 10: its push, amount and level, and a flag for the weapon's
 * special effect. */
void weapon10_fill_damage(Moby *moby, Damage *damage, vu0_q push) {
    Vars *vars = moby->vars;

    damage->flags = 0x800;
    damage->owner = moby;
    damage->amount = weapon_get_level_value(vars->hero->id, 10, 0, 1);
    damage->velocity = push;
    damage->velocity = vu0_set_w(damage->velocity, vu0_w_bits(0x45AFDF66));
    damage->count = 1;
    damage->kind = 3;
    damage->level = weapon_def_get(5, 0)->level;
    damage->class_id = moby->class_id;
    if (weapon_get_omega_mod(vars->hero->id, 10) == 3) {
        damage->flags |= 0x800000;
    }
    if (weapon_get_omega_mod(vars->hero->id, 10) == 7) {
        damage->flags |= 0x80;
    }
    if (weapon_get_omega_mod(vars->hero->id, 10) == 8) {
        damage->flags |= 0x40;
    }
    if (weapon_get_omega_mod(vars->hero->id, 10) == 6) {
        damage->flags |= 0x100;
    }
    if (weapon_get_omega_mod(vars->hero->id, 10) == 5) {
        damage->flags |= 0x400;
    }
}
