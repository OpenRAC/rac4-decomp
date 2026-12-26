#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 challenge_menu_find_marked_group(void);
extern s32 gui_context_current(void);
typedef struct ChallengeGroup {
    char pad[0x30];
    s32 final_challenge;
} ChallengeGroup;
typedef struct ChallengeMenu {
    char pad[0xB2C];
    s32 level;
} ChallengeMenu;
extern ChallengeGroup challenge_menu_groups[];
extern ChallengeMenu challenge_menus[];
extern char level_progress[];

/* Query the current history entry's enabled flag. */
s32 challenge_menu_is_group_completed(void)
{
    ChallengeGroup *p = (ChallengeGroup *)((u32)challenge_menu_groups + challenge_menu_find_marked_group() * 0x34);
    s32 index = gui_context_current();
    s32 offset = p->final_challenge * 12;
    ChallengeMenu *history = challenge_menus + index;
    offset += ((history->level - 1) % 20) * 0x304;
    return (u8)level_progress[offset + 9] != 0;
}
