#include "pal/difficulty.h"
#include "names/pal/game.h"

typedef struct {
    s16 playerIndex;
    s16 entryIndex;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    const Vars *vars;
} Object;

typedef struct {
    u8 pad00[0x2F24];
    f32 maximumHealth;
} Player;

typedef struct {
    u8 pad00[0x2EC];
    f32 baseValue;
} Entry;

typedef struct {
    u8 pad00[0x10];
    f32 multiplier;
    u8 pad14[0x10];
} ScaleEntry;

extern void *local_hero_get(s32);
extern void *func_0053CC58(s32);
extern const ScaleEntry D_L01_003BD588[];

/* Scale the player's maximum health with a minimum result of one. */
s32 func_L01_003D47E0(const Object *object)
{
    const Player *player = local_hero_get(object->vars->playerIndex);
    s32 scaled = (s32)(player->maximumHealth * D_L01_003BD588[D_0021DF64].multiplier);

    return scaled > 0 ? scaled : 1;
}

/* Returns the health a drone gives its vehicle: half of max health times the difficulty row's
   factor, at least 1. */
s32 func_L01_003D4840(const Object *object)
{
    const Entry *entry = func_0053CC58(object->vars->entryIndex);
    s32 scaled = (s32)(entry->baseValue * D_L01_003BD588[D_0021DF64].multiplier * 0.5f);

    return scaled > 0 ? scaled : 1;
}
