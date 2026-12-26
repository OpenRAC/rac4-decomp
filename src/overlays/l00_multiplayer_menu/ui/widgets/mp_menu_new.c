#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpMenuManager MpMenuManager;
struct MpMenuManager {
    char _p0[0x58];
    void *vtable;
    char _p5C[0x4];
    s32 f60;
    char _p64[0xA4];
    s32 current_screen;
    char _p10C[0xC];
    s32 pending_page;
    s32 pending_switch_page;
    s32 pending_push_page;
};

s32 mp_widget_construct_base();
extern s32 mp_menu_manager_vtable[];

/* Constructs the menu manager: sets its vtable, clears the 41 page pointers ending at +0x104 and
   marks every pending page as none. */
void *mp_menu_new(MpMenuManager *menu) {
    s32 *page_slot;
    s32 i;

    mp_widget_construct_base();
    menu->vtable = mp_menu_manager_vtable;
    i = 0x28;
    page_slot = (void *)((u8 *)menu + 0x104);
    menu->f60 = -1;
    menu->pending_page = -1;
    menu->pending_switch_page = -1;
    menu->pending_push_page = -1;
    do {
        *page_slot = 0;
        i -= 1;
        page_slot -= 1;
    } while (i >= 0);
    menu->current_screen = 0;
    return menu;
}
