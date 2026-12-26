#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 interval;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad0[0x2318];
    s32 weapon_id;
    u8 pad231C[0x26E4 - 0x231C];
    s32 inventory;
} Player;

typedef struct {
    u8 pad0[0x42];
    s16 f42;
} WeaponDef;

extern s32 game_frame_count[1];
extern Player *hero_pointers[];

extern s32 weapon_is_selectable(s32);
extern s32 weapon_get_ammo(s32, s32);
extern void weapon_add_ammo(s32, s32, s32);
extern void weapon_remove_ammo(s32, s32, s32);
extern s32 weapon_is_ammoless(s32);
extern WeaponDef *weapon_def_get(s32, s32);
extern void save_select_exit_level(s32, s32);

/* Marks a new state as entered; whether it was new. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* FAKEMATCH: the disc saves $s0, which holds the absolute value of the interval, with sq. The value is a 32-bit variable,
 * and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void ammo_give_take_zone_update(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Gives or takes ammunition at an interval: a positive one takes from the item a player holds, a negative one gives to
 * every item. At the start each player is told which of the two it is. */
void ammo_give_take_zone_update(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    Player *other;
    s32 i, n, item;

    if (enter_state(moby)) {
        for (i = 0, other = hero_pointers[0]; i < 10; i++, other = hero_pointers[i]) {
            if (other != 0) {
                if (vars->interval > 0) {
                    save_select_exit_level(i, -1);
                } else {
                    save_select_exit_level(i, 1);
                }
            }
        }
    }
    for (n = 0, player = hero_pointers[0]; n < 10; n++, player = hero_pointers[n]) {
        if (player != 0) {
            s32 items = player->inventory;

            for (item = 2; item < 20; item++) {
                if (weapon_is_selectable(item) && !weapon_is_ammoless(item)) {
                    if ((vars->interval > 0 && weapon_get_ammo(items, item) && player->weapon_id == item) || vars->interval < 0) {
                        s32 interval = abs_asm(vars->interval);
                        s32 step = (s32)((f32)interval * 60.0f) / weapon_def_get(item, 0)->f42;

                        if (game_frame_count[0] % step == 0) {
                            if (vars->interval > 0) {
                                weapon_remove_ammo(items, item, 1);
                            } else {
                                weapon_add_ammo(items, item, 1);
                            }
                        }
                    }
                }
            }
        }
    }
}
