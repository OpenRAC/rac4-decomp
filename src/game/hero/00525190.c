#include "common.h"
#include "names/resident_data.h"

typedef struct Target {
    char pad0[0x50];
    struct Thing *thing;
} Target;
typedef struct Thing {
    char pad0[0x86];
    s16 state;
} Thing;
typedef struct Hero {
    char pad0[0x3F4];
    s32 busy;
    char pad3F8[0x25CC - 0x3F8];
    s32 anim;
    char pad25D0[0x266D - 0x25D0];
    u8 riding;
    char pad266E[0x2EFC - 0x266E];
    Target *target;
    char pad2F00[0x10];
    s32 player;
} Hero;

typedef struct Game { u8 pad[0xA8]; u8 flags[4]; } Game;
extern Game game_settings;
extern s32 game_state;
/* Returns the hero's flag byte in `game_settings` when the hero can act:
 * not busy, not in game mode 2 or 6, not riding a thing in state 5,
 * and not in animation 0x71, 0x31, 0x1C, 0x8E or 0x8F; otherwise 0. */
s32 func_00525190(Hero *hero)
{
    if (game_settings.flags[hero->player] == 0) {
    fail:
        return 0;
    }
    if (hero->busy != 0) goto fail;
    if (game_state == 2 || game_state == 6) goto fail;
    if (hero->riding && hero->target->thing && hero->target->thing->state == 5) goto fail;
    if (hero->anim == 0x71 || hero->anim == 0x31 || hero->anim == 0x1C
        || hero->anim == 0x8E || hero->anim == 0x8F) goto fail;
    return game_settings.flags[hero->player];
}
