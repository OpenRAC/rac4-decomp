#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 recent_weapons[][3];
typedef struct { char pad[0x98]; s32 flags; char tail[0x1C]; } QuickSelectState;
extern QuickSelectState quick_select[];
/* Puts a weapon into the first empty recent slot unless it is already listed. */
void recent_weapons_add(s32 player, s32 weapon) {
    s32 i, slot = -1;
    for (i = 0; i < 3; i++) {
        if (recent_weapons[player][i] == weapon) return;
        if (slot == -1 && recent_weapons[player][i] == 0) slot = i;
    }
    if (slot != -1) {
        recent_weapons[player][slot] = weapon;
        quick_select[player].flags |= 8;
    }
}
