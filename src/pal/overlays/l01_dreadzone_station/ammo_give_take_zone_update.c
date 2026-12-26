#include "common.h"
#include "vu0.h"
#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern void func_L00_00652E40(s32, s32);
extern s32 weapon_is_selectable(s32);
extern s32 weapon_is_ammoless(s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern void *weapon_def_get(s32, s32);
extern void weapon_remove_ammo(void *, s32, s32);
extern s32 weapon_add_ammo(void *, s32, s32);

/* FAKEMATCH: the disc saves $s0, which holds the size of the rate (a 32-bit word from abs_asm) and a loop counter, with sq. GCC saves
 * with sq only a register that an insn sets in a 128-bit mode. A 128-bit form of the helper gives the sq, but computes the word in
 * $v0 and copies it (15 words differ); no C form gives both. */
void ammo_give_take_zone_update(u8 *obj) __attribute__((register_precision(s0, 128)));

/* Apply a one-time per-player change, then adjust eligible item counts periodically. */
void ammo_give_take_zone_update(u8 *obj)
{
    s32 *rate = *(s32 **)(obj + 0xAC);
    s32 changed;
    u8 *player;
    s32 i;

    if ((obj[0xBE] ^ 1) & 1) {
        obj[0xBE] |= 1;
        changed = 1;
    } else {
        changed = 0;
    }
    if (changed) {
        u8 *player;
        s32 i;
        for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
            if (player) {
                if (*rate > 0)
                    func_L00_00652E40(i, -1);
                else
                    func_L00_00652E40(i, 1);
            }
        }
    }

    for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
        if (player) {
            u8 *items = *(u8 **)(player + 0x26E4);
            s32 id;

            for (id = 2; id < 20; id++) {
                if (!weapon_is_selectable(id) || weapon_is_ammoless(id))
                    continue;
                if ((*rate > 0 && weapon_get_ammo(items, id) && *(s32 *)(player + 0x2318) == id) || *rate < 0) {
                    s32 amount = abs_asm(*rate);
                    u8 *record = weapon_def_get(id, 0);
                    s32 period = (s32)(amount * 50.0f) / *(s16 *)(record + 0x42);

                    if (game_frame_count % period == 0) {
                        if (*rate > 0)
                            weapon_remove_ammo(items, id, 1);
                        else
                            weapon_add_ammo(items, id, 1);
                    }
                }
            }
        }
    }
}
