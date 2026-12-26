#include "common.h"
#include "names/levels.h"

// When there is an object at +0xEC, store arg1 at its +0x284 and call `mp_menu_run_modal_page`(arg0, 0x22).

typedef struct Type2 {
    char _p0[0x284];
    s32 value;
} Type2;

typedef struct MpMenuManager {
    char _p0[0xEC];
    Type2 * value_popup;
} MpMenuManager;

extern void mp_menu_run_modal_page(MpMenuManager *arg0, s32 arg1);

/* Stores `arg1` at +0x284 of the object at +0xEC and runs menu page 0x22 modally; does nothing
   without the object. */
void mp_menu_show_game_info(MpMenuManager *menu, s32 arg1) {
    Type2 *popup = menu->value_popup;

    if (popup != 0) {
        popup->value = arg1;
        mp_menu_run_modal_page(menu, 0x22);
    }
}
