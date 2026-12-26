#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 gui_context_current(void);

typedef struct ChallengeGroup {
    char pad[8];
    s32 first_challenge;
    char pad2[0x28];
} ChallengeGroup;

typedef struct ChallengeMenu {
    char pad[0xB2C];
    s32 level;
} ChallengeMenu;

extern ChallengeGroup challenge_menu_groups[];
extern ChallengeMenu challenge_menus[];
extern u8 level_progress[];

/* Scan five entries for one whose bit 1 at +8 is set under the current slot. */
s32 challenge_menu_find_marked_group(void)
{
    ChallengeMenu *history = challenge_menus + gui_context_current();
    s32 found = -1;
    s32 i;
    s32 slot = history->level - 1;

    for (i = 0; i < 5; i++) {
        s32 m = slot % 20;
        s32 offset = challenge_menu_groups[i].first_challenge * 12 + m * 0x304;
        s32 flag = level_progress[offset + 8];
        if ((flag >> 1) & 1) {
            found = i;
        }
    }
    return found;
}
