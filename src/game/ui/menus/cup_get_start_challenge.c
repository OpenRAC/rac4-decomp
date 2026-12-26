#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 flags;
} E_EEA0;
extern E_EEA0 level_progress[];

/* Maps a cup index 0 to 4 to 1 to 5, then replaces it with the last of the first seven level
   records whose flag bit 1 is set. */
s32 cup_get_start_challenge(u32 cup) {
    s32 result = 1;
    s32 i;
    switch (cup) {
    case 0:
        result = 1;
        break;
    case 1:
        result = 2;
        break;
    case 2:
        result = 3;
        break;
    case 3:
        result = 4;
        break;
    case 4:
        result = 5;
        break;
    }
    for (i = 0; i < 7; i++) {
        if (((level_progress[i].flags & 0xFF) >> 1) & 1) {
            result = i;
        }
    }
    return result;
}
