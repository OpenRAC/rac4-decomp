#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 _p0[0x1A4];
    u32 flags;
} Pad_001EE680;

typedef struct {
    u8 _p0[0xA8];
    u8 active;
} Menu_0074C950;

typedef struct {
    u8 _p0[0x108];
    Menu_0074C950 *menu;
    u8 _p10C[0xC];
    s32 state;
} MenuManager;

typedef struct {
    u8 _p0[0x294];
    u8 x294;
    u8 _p295[3];
    u8 x298;
} MpJoinMenu;

extern Pad_001EE680 main_pad;
extern MenuManager *mp_menu_manager;

extern void mp_menu_play_sound(s32 id);
extern void func_L00_0074C940(MpJoinMenu *);
extern void music_play_random_in_range(s32, s32, s32);
extern void mp_join_add_players(MpJoinMenu *);
extern void mp_join_cancel_players(MpJoinMenu *);
extern void mp_join_remove_players(MpJoinMenu *);
extern void mp_join_toggle_ready(MpJoinMenu *);
extern void mp_join_update_skins(MpJoinMenu *);
extern void mp_join_update_rows(MpJoinMenu *);
extern void mp_join_update_second_choice(MpJoinMenu *);
extern s32 mp_join_all_ready(MpJoinMenu *);
extern void mp_join_start_game(MpJoinMenu *);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box_pal(MenuManager *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

/* Updates the player join screen each frame: handles back, adds and removes players, updates
   their choices, and when everyone is ready asks for confirmation before starting. Returns 1. */
s32 mp_join_update(MpJoinMenu *menu) {
    Menu_0074C950 *dialog;
    Menu_0074C950 *popup;
    MenuManager *context;
    s32 title;
    s32 message;

    if (main_pad.flags & 0x40) {
        menu->x298 = 1;
    }
    dialog = mp_menu_manager->menu;
    popup = 0;
    if (dialog != 0 && dialog->active == 1) {
        popup = dialog;
    }
    if (popup != 0) {
        return 1;
    }
    if (main_pad.flags & 0x10) {
        mp_menu_play_sound(0x12);
        func_L00_0074C940(menu);
        mp_menu_manager->state = 0x17;
        music_play_random_in_range(0, 0, 0x400);
    }
    mp_join_add_players(menu);
    mp_join_cancel_players(menu);
    mp_join_remove_players(menu);
    mp_join_toggle_ready(menu);
    mp_join_update_skins(menu);
    mp_join_update_rows(menu);
    mp_join_update_second_choice(menu);
    if (mp_join_all_ready(menu) != 0) {
        context = mp_menu_manager;
        title = text_get(0xFDD);
        message = text_get(0x305C);
        if (mp_menu_show_message_box_pal(context, title, message, 0x14, 0.6f, 0, 0, 0) == 4) {
            mp_join_start_game(menu);
            return 1;
        }
        menu->x294 = 0;
    }
    return 1;
}
