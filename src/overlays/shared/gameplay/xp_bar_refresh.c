#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x8];
    s32 xp;
    u8 padC[0x8];
    f32 shown_xp;
    u8 pad18[0x18];
    s32 level;
    s32 pad34;
    s32 next_xp;
} PlayerXp;

typedef struct {
    s16 val;
    s16 pad;
} XpEntry;

extern PlayerXp player_progress;
extern XpEntry xp_level_table[];

/* Finds the experience span of the level the shown experience total is in, first setting that
   total from the player's experience if it is unset, and clears the hero's fields at +0x2FB8 and
   +0x2FBC. */
void xp_bar_refresh(u8 *hero) {
    if (player_progress.level == 0 || player_progress.next_xp == 0) {
        player_progress.shown_xp = (f32)player_progress.xp;
    }
    hero[0x2FB8] = 0;
    *(s32 *)(hero + 0x2FBC) = 0;
    {
        XpEntry *entry = xp_level_table;
        s32 total = 0;
        s32 i = 0;
        do {
            if (i < 40) {
                total += entry->val;
            } else if (i < 90) {
                total += (i + 35) * 40;
            } else {
                total += (i - 40) * 100;
            }
            if (player_progress.xp < total) {
                break;
            }
            player_progress.next_xp = total;
            i++;
            entry++;
        } while (i < 999);
        player_progress.level = (s32)player_progress.shown_xp;
        player_progress.next_xp = total - player_progress.next_xp;
    }
}
