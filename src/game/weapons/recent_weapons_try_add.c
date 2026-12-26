#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_is_selectable(s32);
extern void *weapon_def_get(s32, s32);
void recent_weapons_add(s32 arg0, s32 arg1);
typedef struct QuickSelectState {
    char pad[0x98];
    s32 flags;
    char pad9C[0x1c];
} QuickSelectState;
extern QuickSelectState quick_select[];
/* Mark the indexed entry after validating the requested object. */
s32 recent_weapons_try_add(s32 index, s32 value)
{
    if (weapon_is_selectable(value) && *((u8 *)weapon_def_get(value, 0) + 0x28)) {
        recent_weapons_add(index, value);
        quick_select[index].flags |= 4;
        return 1;
    }
    return 0;
}
