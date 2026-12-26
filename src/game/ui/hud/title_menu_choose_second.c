#include "common.h"
#include "names/core.h"
#include "names/game.h"
s32 D_0021F668 = 0;
extern s32 func_004A1DE0(void), sound_update(void), snd_dispatch_callbacks(void);
extern const char *text_get(s32);
extern void func_004A2148(s32), func_004A22D8(s32), ui_menu_push_page(s32, s32);
extern s32 sound_play_by_index(s32, s32, void *);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
/* When func_004A1DE0 returns zero, shows a message box and remembers that it is up; otherwise
   waits out the same command as `title_menu_choose_first`, sets the flag and switches to entry 33. */
void title_menu_choose_second(void)
{
    if (!func_004A1DE0()) {
        D_0021F668 = 1;
        ui_message_box_open(0, text_get(0x377F), func_004A2148, 0, 0, 0, 0, -1.0f);
    } else {
        sound_play_by_index(11, 0, 0);
        sound_update();
        while (snd_dispatch_callbacks()) {
        }
        func_004A22D8(1);
        ui_menu_push_page(0, 33);
    }
}
