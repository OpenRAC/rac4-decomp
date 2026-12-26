#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_menu_manager;
extern s32 D_00171DC4[];
extern s32 D_L00_00221484;
s32 D_00221494 = 0;

extern void mp_menu_play_sound(s32 id);
extern s32 text_get(s32 id);
extern s32 mp_menu_show_message_box_pal(s32 a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

s32 func_L00_00757C28(void) {
    mp_menu_play_sound(0x6C);
    if (mp_menu_show_message_box_pal(mp_menu_manager, 0, text_get(0x1CAA), 3, 0.6f, 0, 1, 0) == 1) {
        D_00171DC4[0] = D_L00_00221484;
        mp_menu_play_sound(0x6D);
        D_00221494 = 7;
    } else {
        mp_menu_play_sound(0x6E);
    }
    return 1;
}
