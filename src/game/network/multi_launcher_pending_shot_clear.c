/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 id;
    s32 stamp;
} Entry;

extern Entry multi_launcher_pending_shots[];
extern s32 online_session_state[];

/* Frees the first of 8 records with this id whose time stamp is within 2000 of the current time,
   by setting its id to -1. */
void multi_launcher_pending_shot_clear(s32 id)
{
    Entry *entry;
    s32 index;

    for (index = 0, entry = multi_launcher_pending_shots; index < 8; ++index, ++entry) {
        if (entry->id == id && (s32)((u32)online_session_state[0x218 / sizeof(s32)] - 2000U) < entry->stamp) {
            entry->id = -1;
            return;
        }
    }
}
