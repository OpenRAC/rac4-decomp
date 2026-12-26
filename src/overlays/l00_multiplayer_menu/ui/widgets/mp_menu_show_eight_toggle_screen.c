/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/ui/widgets/mp_menu_show_eight_toggle_screen.c, with the US names. */
#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[632];
    u8 is_cancelled;
} Type2;

typedef struct MpMenuManager {
    u8 pad0[252];
    Type2 *eight_toggle_screen;
} MpMenuManager;

extern void mp_menu_run_modal_page(void *arg0, s32 arg1, s32 arg2);
extern void mp_eight_toggle_screen_set_flags(void *arg0);
extern void mp_eight_toggle_screen_get_flags(void *arg0, s32 arg1);

/* Prepares the object at +0xFC, runs menu page 0x26 modally with the given poll, then, if the
   object's byte at +0x274 is clear, passes `arg1` to a second routine on it. */
void mp_menu_show_eight_toggle_screen(MpMenuManager *menu, s32 arg1, s32 poll) {
    Type2 *popup;

    popup = menu->eight_toggle_screen;
    if (popup != NULL) {
        mp_eight_toggle_screen_set_flags(popup);
        mp_menu_run_modal_page(menu, 38, poll);
        if (popup->is_cancelled == 0) {
            mp_eight_toggle_screen_get_flags(popup, arg1);
        }
    }
}
