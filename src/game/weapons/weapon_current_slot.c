#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x24];
    s32 first;
    s32 second;
    u8 pad2C[0x8C];
} Entry;
extern Entry quick_select[];
extern s32 recent_weapons[][3];

/* Returns the slot holding the player's current weapon: the override, else the second override,
   else the newest recent weapon. */
s32 *weapon_current_slot(s32 player)
{
    Entry *menu = &quick_select[player];
    if (menu->first != 0) {
        return &menu->first;
    }
    if (menu->second != 0) {
        return &menu->second;
    }
    return recent_weapons[player];
}
