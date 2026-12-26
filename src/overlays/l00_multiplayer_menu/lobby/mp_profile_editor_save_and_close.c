#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef void (*Fn)(u8 *);
extern u8 mp_profile_records[];
extern s32 frontend_return_screen;
extern void mp_profiles_save_backup(void);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern void mp_menu_play_sound(s32);
s32 mp_edited_profile_index = 0;
u8 D_0021F464 = 0;
s32 D_002213D4 = 0;

/* Marks the edited profile as saved, clears its password when bit 0 of its flags is off, updates
   the saved copy, requests a memory card save and closes the screen. */
void mp_profile_editor_save_and_close(u8 *screen) {
    u8 *profile = mp_profile_records + mp_edited_profile_index * 0x1E0;

    profile[0xDC] = 1;
    if ((profile[0x40] & 1) == 0) {
        profile[0x2D] = 0;
    }
    mp_profiles_save_backup();
    D_0021F464 = 0;
    game_state_request(0x10, 1, 1, 0, 0);
    frontend_return_screen = 6;
    (*(Fn *)(*(u8 **)(screen + 0x58) + 0x140))(screen);
    mp_menu_play_sound(0x72);
    D_002213D4 = 0;
}
