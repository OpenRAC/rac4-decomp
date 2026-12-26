#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 weapon;
    u8 keep_ammo_full, starts_active, alt;
} State;
typedef struct {
    u8 pad[0x2318];
    s32 current;
    u8 gap[0x370];
    s32 other;
    u8 rest[0x54];
    void *inventory;
} Player;
typedef struct {
    u8 pad00[0x20], state;
    u8 pad21[0xAC - 0x21];
    State *settings;
    u8 padB0[14];
    u8 flags;
} Controller;

extern Player *D_L01_003660F8[];
extern s32 game_state, game_frame_count;
extern void moby_set_state(void *, s32, s32);
/* In level 01, PAL 0x5DBDC8 forwards both arguments unchanged to func_00498098 at 0x5DD4F8. */
extern void map_selection_begin_level(s32 index, s32 enabled);
extern void hero_remove_withheld_weapons(Player *);
extern void player_progress_forced_weapon_remove(s32);
extern void weapon_set_level(void *, s32, s32);
extern void weapon_set_ammo(void *, s32, s32);
extern s32 func_L00_005A00F8(void);
extern s32 player_progress_forced_weapon_has(s32);
extern s32 weapon_get_level(void *, s32);
extern s32 player_progress_forced_weapon_add(s32);
extern s32 hero_equip_weapon_slot(Player *, s32);
extern void *weapon_def_get(s32, s32);

/* Updates a controller that forces a weapon on every player: in state 1 it gives and equips the
   weapon (refilling ammo if set), and on entering state 2 it may take the withheld weapons away.
   Starts in state 1 or 2 by its setting. */
void forced_weapon_update(Controller *moby) {
    State *settings = moby->settings;
    Player *p;
    s32 i, entered;
    if (!moby->state) {
        if (settings->starts_active)
            moby_set_state(moby, 1, -1);
        else
            moby_set_state(moby, 2, -1);
    }
    if (game_state == 2 || func_L00_005A00F8())
        return;
    if (moby->state == 2) {
        if ((moby->flags ^ 1) & 1) {
            moby->flags |= 1;
            entered = 1;
        } else
            entered = 0;
        if (entered) {
            for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
                if (p)
                    map_selection_begin_level(i, 0);
            }
            if (player_progress_forced_weapon_has(settings->weapon)) {
                for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
                    if (p)
                        hero_remove_withheld_weapons(p);
                }
                player_progress_forced_weapon_remove(settings->weapon);
            }
        }
    } else if (moby->state == 1) {
        if ((moby->flags ^ 1) & 1)
            moby->flags |= 1;
        for (i = 0, p = D_L01_003660F8[0]; i < 10; p = D_L01_003660F8[++i]) {
            if (p) {
                map_selection_begin_level(i, 1);
                if (p->current != settings->weapon && (!settings->alt || (p->current != 1 && p->other != 1))) {
                    if (weapon_get_level(p->inventory, settings->weapon) == -1) {
                        if (!player_progress_forced_weapon_add(settings->weapon))
                            return;
                        weapon_set_level(p->inventory, settings->weapon, 0);
                    }
                    hero_equip_weapon_slot(p, settings->weapon);
                }
                if (settings->keep_ammo_full || game_frame_count < 5)
                    weapon_set_ammo(p->inventory, settings->weapon, *(s16 *)((u8 *)weapon_def_get(settings->weapon, 0) + 0x42));
            }
        }
    }
}
