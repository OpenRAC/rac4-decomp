#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type2 Type2;

typedef struct Type3 {
    u8 pad0[0x13C];
    void (*f13C)(Type2 *);
    void (*f140)(Type2 *);
    s32 (*f144)(Type2 *);
    void (*f148)(Type2 *, s32);
    s32 (*f14C)(Type2 *);
    void (*f150)(Type2 *, s32);
} Type3;

struct Type2 {
    u8 pad0[0xC];
    Type2 *fC;
    u8 pad10[0x58 - 0x10];
    Type3 *f58;
    u8 pad5C[0xA8 - 0x5C];
    u8 fA8;
    u8 fA9;
};

typedef struct Type1 {
    u8 pad0[0x64];
    Type2 *f64[(0x108 - 0x64) / 4];
    Type2 *f108;
    s32 f10C;
    u8 pad110[0x118 - 0x110];
    s32 f118;
    s32 f11C;
    s32 f120;
} Type1;

extern void gui_context_select(s32);
extern void mp_menu_play_transition_sound(Type1 *, s32, s32);

/* PAL version of func_L00_00719430: menu page switch, handle back (0x2A), pending push
   (+0x120), pending switch (+0x11C / +0x118); on PAL the pending field and +0x10C are
   cleared before the new page's handlers run. */
void mp_menu_change_page(Type1 *menu) {
    s32 previous_page_arg = -1;
    s32 previous_page = -1;
    s32 target_page;
    s32 pending_page;
    Type2 *next_screen;
    Type2 *old_screen;
    u8 v;
    s32 one;

    if (menu->f108 != 0) {
        previous_page = menu->f108->f58->f144(menu->f108);
    }
    pending_page = menu->f118;
    if (pending_page == 0x2A) {
        v = menu->f108->fA8;
        if (v == 1) {
            if (menu->f108->fA9 == v) {
                gui_context_select(4);
            }
            menu->f108->f58->f140(menu->f108);
            if (menu->f108->fA9 == v) {
                gui_context_select(0);
            }
            menu->f108 = menu->f108->fC;
        } else {
            target_page = menu->f108->f58->f14C(menu->f108);
            mp_menu_play_transition_sound(menu, menu->f108->f58->f144(menu->f108), target_page);
            if (target_page != previous_page_arg) {
                menu->f108->f58->f140(menu->f108);
                menu->f108 = menu->f64[target_page];
                menu->f108->f58->f150(menu->f108, previous_page);
                menu->f118 = -1;
                menu->f10C = 0;
                menu->f108->f58->f13C(menu->f108);
            }
        }
        menu->f10C = 0;
        menu->f118 = -1;
        return;
    }
    if (menu->f120 != -1) {
        if (menu->f108 != 0) {
            previous_page_arg = menu->f108->f58->f144(menu->f108);
        }
        old_screen = menu->f108;
        next_screen = menu->f64[menu->f120];
        menu->f108 = next_screen;
        next_screen->fC = old_screen;
        menu->f108->f58->f150(menu->f108, previous_page);
        menu->f108->f58->f148(menu->f108, previous_page_arg);
        one = 1;
        menu->f108->fA8 = one;
        if (old_screen->f58->f144(old_screen) == 0xA || old_screen->f58->f144(old_screen) == 0x11 ||
            old_screen->f58->f144(old_screen) == 0x19 || old_screen->f58->f144(old_screen) == 0x1C ||
            old_screen->f58->f144(old_screen) == 0x1E || old_screen->f58->f144(old_screen) == 0x23 ||
            old_screen->fA9 == one) {
            menu->f108->fA9 = 1;
        } else {
            menu->f108->fA9 = 0;
        }
        if (menu->f108->fA9 == 1) {
            gui_context_select(4);
        }
        menu->f10C = 0;
        menu->f120 = -1;
        menu->f108->f58->f13C(menu->f108);
        if (menu->f108->fA9 == 1) {
            gui_context_select(0);
        }
        return;
    }
    if (menu->f11C != -1) {
        if (menu->f108 != 0) {
            previous_page_arg = menu->f108->f58->f14C(menu->f108);
            menu->f108->f58->f140(menu->f108);
        }
        menu->f108 = menu->f64[menu->f11C];
        menu->f11C = -1;
        menu->f10C = 0;
        menu->f108->f58->f150(menu->f108, previous_page);
        menu->f108->f58->f148(menu->f108, previous_page_arg);
        menu->f108->fA8 = 0;
        menu->f108->fA9 = 0;
        menu->f108->f58->f13C(menu->f108);
    } else if (pending_page != -1) {
        if (menu->f108 != 0) {
            previous_page_arg = menu->f108->f58->f144(menu->f108);
            menu->f108->f58->f140(menu->f108);
        }
        menu->f108 = menu->f64[menu->f118];
        menu->f118 = -1;
        menu->f10C = 0;
        menu->f108->f58->f150(menu->f108, previous_page);
        menu->f108->f58->f148(menu->f108, previous_page_arg);
        menu->f108->fA8 = 0;
        menu->f108->fA9 = 0;
        menu->f108->f58->f13C(menu->f108);
    }
}
