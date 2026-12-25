#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x27B];
    u8 active;
} Link;

typedef struct {
    u8 pad00[0x25CC];
    s32 state;
    u8 pad25D0[4];
    s32 field25D4;
    u8 pad25D8[0x26E4 - 0x25D8];
    u8 *inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EFC - 0x2E24];
    Link *link;
} Player;

typedef struct {
    s32 kind;
} PickupVars;

typedef struct {
    u8 pad00[0xAC];
    PickupVars *vars;
} Pickup;

extern u8 *match_rules;

extern s32 item_stand_event_pending_taken(void *);
extern s32 func_L41_0043A328(void *);
extern s32 func_L41_0043A338(void *);
extern s32 func_L41_0043A5A8(s32);
extern s32 func_00548DA0(u8 *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern s16 weapon_get_max_ammo(s32, s32);

/* The linked object contributes a byte flag only while the player is in state 0x31. */
static inline long linkedState(Player *player)
{
    long active = 0;
    s32 match;

    if (player->link && player->link->active) {
        match = player->state == 0x31;
        active = match;
    }
    return active;
}

/* Check whether the player can take the pickup, including the inventory limit. */
s32 func_L41_0043B708(Player *player, Pickup *pickup)
{
    s32 allowed = 0;
    s32 item;

    if (item_stand_event_pending_taken(pickup))
        goto end;
    if (player->field25D4 == 0x14)
        goto end;
    if (linkedState(player) & 0xFF)
        goto end;
    if (player->state == 0x31)
        goto end;
    if (!(player->health > 0.0f))
        goto end;

    if (func_L41_0043A328(pickup)) {
        item = func_L41_0043A5A8(pickup->vars->kind);
        if (!item)
            goto end;
        if ((u8)func_00548DA0(player->inventory, item)) {
            if (match_rules[0x20])
                goto end;
            if (weapon_get_ammo(player->inventory, item) >= weapon_get_max_ammo((s32)player->inventory, item))
                goto end;
        }
        allowed = 1;
    } else {
        func_L41_0043A338(pickup);
    }
end:
    return allowed;
}
