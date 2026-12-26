#include "pal/global_002215D0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct {
    s32 mode;
    u8 pad[0x4B];
    u8 active;
    s32 field50;
    s32 dispatchMode;
    s32 argument;
} State;
extern State pause_menu;
extern void *first_player_pad;
u8 D_0021FBD4 = 0;
extern void occlusion_apply_level_fallback(void), func_00489F10(s32), voice_streams_pause_all(void *, s32), gui_id_base_reset(void *), sound_play_by_index(u32, s32, void *), pad_reset_input(void *);
extern s32 snd_queue_command_16(s32), ui_menu_get_page(s32), snd_dispatch_callbacks(void), gui_context_current_pal(void), gui_context_select(s32), gui_queue_screen(void *);
extern void *pause_menu_get_screen(void);
/* Opens the pause menu: suspends HUD, sound and input handling, records the requested page
   unless one is active, and registers its screen under context 4. */
void pause_menu_open(s32 page)
{
    s32 old;
    occlusion_apply_level_fallback();
    snd_queue_command_16(0xCD);
    if (ui_menu_get_page(0) != 24)
        func_00489F10(0);
    voice_streams_pause_all(&D_002215D0__pal, 1);
    snd_dispatch_callbacks();
    if (!pause_menu.active)
        pause_menu.mode = page;
    old = gui_context_current_pal();
    gui_context_select(4);
    gui_id_base_reset(pause_menu_get_screen());
    gui_queue_screen(pause_menu_get_screen());
    gui_context_select(old);
    if (D_0021FBD4) {
        D_0021FBD4 = 0;
        sound_play_by_index(0xFFFFFFFFU, 0, 0);
    }
    if (first_player_pad)
        pad_reset_input(first_player_pad);
}
