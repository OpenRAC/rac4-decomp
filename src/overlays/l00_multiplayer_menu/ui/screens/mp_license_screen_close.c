#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_0071BE80(s32);
extern void font_set_color_codes_level(s32);
extern void mp_screen_close_widgets(s32);
extern void mp_news_clear_license(s32, void *);
extern u8 *mp_session;

/* Closes a menu screen: first calls a hook when the network object's flag is clear, then runs
   the base close and turns embedded text color codes back on. */
void mp_license_screen_close(s32 menu) {
    if ((*(u8 **)(mp_session + 0x34))[0x28] == 0) {
        mp_news_clear_license(*(s32 *)(mp_session + 0x68), mp_session);
    }
    mp_screen_close_widgets(menu);
    func_0071BE80(menu);
    font_set_color_codes_level(1);
}
