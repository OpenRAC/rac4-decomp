#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct PlayerProgress {
    u8 pad[0x29];
    u8 list[4];
} PlayerProgress;
extern PlayerProgress player_progress;
extern u8 player_forced_weapons[];

/* Returns 1 if arg is already in the four-byte list at +0x29, else stores it in the first free slot (0 if none). */
s32 player_progress_forced_weapon_add(s32 arg) {
    s32 slot = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        u8 v = player_forced_weapons[i];
        if (v == arg) {
            return 1;
        }
        if (v == 0) {
            slot = i;
            i = 4;
        }
    }
    if (slot != -1) {
        player_progress.list[slot] = arg;
        return 1;
    }
    return 0;
}
