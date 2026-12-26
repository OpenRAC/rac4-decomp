#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32);
extern void *challenge_menu_get_screen(s32);
extern void gui_id_base_reset(void *);
extern s32 gui_queue_screen(void *);
extern void ui_play_sound(s32);
extern u8 D_0021F8E8;
typedef struct ChallengeMenu {
    char pad[0x10];
    s32 flags;
    char pad14[0xB1C];
} ChallengeMenu;
extern ChallengeMenu challenge_menus[];

/* Reset the selected descriptor, restore the slot and mark its state pending. */
void challenge_menu_open(s32 index)
{
    s32 saved = gui_context_current();
    gui_context_select(index);
    gui_id_base_reset(challenge_menu_get_screen(index));
    gui_queue_screen(challenge_menu_get_screen(index));
    gui_context_select(saved);
    if (!D_0021F8E8)
        ui_play_sound(5);
    else
        D_0021F8E8 = 0;
    challenge_menus[index].flags |= 4;
}
