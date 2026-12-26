#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Hero Hero;
typedef struct Vtable {
    u8 pad[0x4C];
    s32 (*inventory)(Hero *);
} Vtable;
struct Hero {
    u8 pad0[0x14];
    Vtable *vtable;
    u8 pad1[0x22F0 - 0x18];
    void *equipped;
    u8 pad2[0x2318 - 0x22F4];
    s32 current;
    u8 pad3[0x266D - 0x231C];
    u8 active;
    u8 pad4[0x26E4 - 0x266E];
    void *inventory;
    u8 pad5[0x2F14 - 0x26E8];
    s32 player;
    u8 pad6[0xC];
    f32 health;
};
typedef struct Mode {
    u8 pad[0x32];
    u8 active;
} Mode;
extern s32 is_online_game;
extern Mode *match_rules;
extern void hero_queue_weapon_hints(Hero *, s32);
extern void weapon_give(void *, s32, s32, s32, s32);
extern void weapon_unlock(void *, s32, void *);
extern void recent_weapons_try_add_allowed(s32, s32, s32);
/* Gives the hero a weapon: queues its hints, sets its level in the inventory and, for a local
   player, registers it for the player's slot. */
void hero_give_weapon(Hero *h, s32 item, s32 amount, s32 value)
{
    hero_queue_weapon_hints(h, item);
    weapon_give(h->inventory, item, amount, 1, 0);
    if (is_online_game == 1 && match_rules->active && h->player == 1 && h->health == 200.0f) {
        void *equipped = 0;
        if (h->current == item)
            equipped = h->equipped;
        weapon_unlock(h->inventory, item, equipped);
    }
    if (h->active)
        recent_weapons_try_add_allowed(h->vtable->inventory(h), item, value);
}
