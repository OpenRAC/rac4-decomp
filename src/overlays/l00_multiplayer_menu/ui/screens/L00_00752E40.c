#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern void mp_menu_play_sound(s32);
extern void *mp_menu_manager;
extern s32 mp_profile_editor_saved_setting;
extern s32 D_002213D4;
extern s32 D_00171D44[];

// Opens the 0x1CAA dialog; on a yes answer copies the selection and sets state 7.
s32 func_L00_00752E40(void) {
    s32 *p;
    mp_menu_play_sound(0x6C);
    if (mp_menu_show_message_box(mp_menu_manager, 0, func_L00_005C9F50(0x1CAA), 3, 0, 1, 0, 0.6f) == 1) {
        p = D_00171D44;
        p[0] = mp_profile_editor_saved_setting;
        mp_menu_play_sound(0x6D);
        D_002213D4 = 7;
    } else {
        mp_menu_play_sound(0x6E);
    }
    return 1;
}
