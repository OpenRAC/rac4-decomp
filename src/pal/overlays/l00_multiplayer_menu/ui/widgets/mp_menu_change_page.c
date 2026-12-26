#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct MpScreen MpScreen;

typedef struct Type3 {
    u8 pad0[0x13C];
    void (*on_enter)(MpScreen *);
    void (*on_exit)(MpScreen *);
    s32 (*page_id)(MpScreen *);
    void (*f148)(MpScreen *, s32);
    s32 (*f14C)(MpScreen *);
    void (*set_previous_page)(MpScreen *, s32);
} Type3;

struct MpScreen {
    u8 pad0[0xC];
    MpScreen *parent;
    u8 pad10[0x58 - 0x10];
    Type3 *vtable;
    u8 pad5C[0xA8 - 0x5C];
    u8 fA8;
    u8 fA9;
};

typedef struct MpMenuManager {
    u8 pad0[0x64];
    MpScreen *screens[(0x108 - 0x64) / 4];
    MpScreen *current_screen;
    s32 f10C;
    u8 pad110[0x118 - 0x110];
    s32 pending_page;
    s32 pending_switch_page;
    s32 pending_push_page;
} MpMenuManager;

extern void gui_context_select(s32);
extern void mp_menu_play_transition_sound(MpMenuManager *, s32, s32);

/* PAL version of func_L00_00719430: menu page switch, handle back (0x2A), pending push
   (+0x120), pending switch (+0x11C / +0x118); on PAL the pending field and +0x10C are
   cleared before the new page's handlers run. */
void mp_menu_change_page(MpMenuManager *menu) {
    s32 previous_page_arg = -1;
    s32 previous_page = -1;
    s32 target_page;
    s32 pending_page;
    MpScreen *next_screen;
    MpScreen *old_screen;
    u8 v;
    s32 one;

    if (menu->current_screen != 0) {
        previous_page = menu->current_screen->vtable->page_id(menu->current_screen);
    }
    pending_page = menu->pending_page;
    if (pending_page == 0x2A) {
        v = menu->current_screen->fA8;
        if (v == 1) {
            if (menu->current_screen->fA9 == v) {
                gui_context_select(4);
            }
            menu->current_screen->vtable->on_exit(menu->current_screen);
            if (menu->current_screen->fA9 == v) {
                gui_context_select(0);
            }
            menu->current_screen = menu->current_screen->parent;
        } else {
            target_page = menu->current_screen->vtable->f14C(menu->current_screen);
            mp_menu_play_transition_sound(menu, menu->current_screen->vtable->page_id(menu->current_screen), target_page);
            if (target_page != previous_page_arg) {
                menu->current_screen->vtable->on_exit(menu->current_screen);
                menu->current_screen = menu->screens[target_page];
                menu->current_screen->vtable->set_previous_page(menu->current_screen, previous_page);
                menu->pending_page = -1;
                menu->f10C = 0;
                menu->current_screen->vtable->on_enter(menu->current_screen);
            }
        }
        menu->f10C = 0;
        menu->pending_page = -1;
        return;
    }
    if (menu->pending_push_page != -1) {
        if (menu->current_screen != 0) {
            previous_page_arg = menu->current_screen->vtable->page_id(menu->current_screen);
        }
        old_screen = menu->current_screen;
        next_screen = menu->screens[menu->pending_push_page];
        menu->current_screen = next_screen;
        next_screen->parent = old_screen;
        menu->current_screen->vtable->set_previous_page(menu->current_screen, previous_page);
        menu->current_screen->vtable->f148(menu->current_screen, previous_page_arg);
        one = 1;
        menu->current_screen->fA8 = one;
        if (old_screen->vtable->page_id(old_screen) == 0xA || old_screen->vtable->page_id(old_screen) == 0x11 ||
            old_screen->vtable->page_id(old_screen) == 0x19 || old_screen->vtable->page_id(old_screen) == 0x1C ||
            old_screen->vtable->page_id(old_screen) == 0x1E || old_screen->vtable->page_id(old_screen) == 0x23 ||
            old_screen->fA9 == one) {
            menu->current_screen->fA9 = 1;
        } else {
            menu->current_screen->fA9 = 0;
        }
        if (menu->current_screen->fA9 == 1) {
            gui_context_select(4);
        }
        menu->f10C = 0;
        menu->pending_push_page = -1;
        menu->current_screen->vtable->on_enter(menu->current_screen);
        if (menu->current_screen->fA9 == 1) {
            gui_context_select(0);
        }
        return;
    }
    if (menu->pending_switch_page != -1) {
        if (menu->current_screen != 0) {
            previous_page_arg = menu->current_screen->vtable->f14C(menu->current_screen);
            menu->current_screen->vtable->on_exit(menu->current_screen);
        }
        menu->current_screen = menu->screens[menu->pending_switch_page];
        menu->pending_switch_page = -1;
        menu->f10C = 0;
        menu->current_screen->vtable->set_previous_page(menu->current_screen, previous_page);
        menu->current_screen->vtable->f148(menu->current_screen, previous_page_arg);
        menu->current_screen->fA8 = 0;
        menu->current_screen->fA9 = 0;
        menu->current_screen->vtable->on_enter(menu->current_screen);
    } else if (pending_page != -1) {
        if (menu->current_screen != 0) {
            previous_page_arg = menu->current_screen->vtable->page_id(menu->current_screen);
            menu->current_screen->vtable->on_exit(menu->current_screen);
        }
        menu->current_screen = menu->screens[menu->pending_page];
        menu->pending_page = -1;
        menu->f10C = 0;
        menu->current_screen->vtable->set_previous_page(menu->current_screen, previous_page);
        menu->current_screen->vtable->f148(menu->current_screen, previous_page_arg);
        menu->current_screen->fA8 = 0;
        menu->current_screen->fA9 = 0;
        menu->current_screen->vtable->on_enter(menu->current_screen);
    }
}
