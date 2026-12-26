#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    u8 _p0[0x44];
    s32 (*get_hint)(Widget *);
    u8 _p48[0x64 - 0x48];
    void (*set_color)(Widget *, u32);
    u8 _p68[0xE8 - 0x68];
    void (*set_text)(Widget *, s32);
} WidgetVtbl;

struct Widget {
    u8 _p0[0x58];
    WidgetVtbl *vt;
};

typedef struct FourToggleScreen {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x260 - 0x234];
    s32 toggles[4];
    s32 cursor;
    u8 x274;
} FourToggleScreen;

typedef struct MenuManager {
    u8 _p0[0x118];
    s32 x118;
} MenuManager;

extern MenuManager *mp_menu_manager;

extern s32 mp_four_toggle_screen_string(s32);
extern s32 mp_menu_play_sound(s32);
extern s32 mp_screen_next_selectable(FourToggleScreen *, s32);
extern s32 mp_screen_previous_selectable(FourToggleScreen *, s32);
extern s32 mp_screen_set_selection(FourToggleScreen *, s32, s32);
extern s32 mp_screen_input_selected_widget_ntsc(FourToggleScreen *, s32);
extern void mp_screen_set_hint(FourToggleScreen *, u32);

/* Menu message handler: 5/6 store 0x2A in `mp_menu_manager`->x118, 7 toggles x260[x270], 1-4 move the cursor, others go to `mp_screen_input_selected_widget_ntsc`. */
s32 mp_four_toggle_screen_input(FourToggleScreen *s, s32 msg)
{
    s32 old;
    s32 v;

    s->items[0]->vt->set_text(s->items[0], mp_four_toggle_screen_string(s->cursor));
    if (msg == 5 || msg == 6) {
        if (msg == 5) {
            s->x274 = 1;
            mp_menu_play_sound(0xB9);
        } else {
            mp_menu_play_sound(0xB8);
        }
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if (msg == 7) {
        mp_menu_play_sound(0xB6);
        s->toggles[s->cursor] = !s->toggles[s->cursor];
        if (s->toggles[s->cursor] != 0) {
            s->items[s->cursor + 1]->vt->set_color(s->items[s->cursor + 1], 0x70B6AB9E);
        } else {
            s->items[s->cursor + 1]->vt->set_color(s->items[s->cursor + 1], 0x80404040);
        }
        return 1;
    }
    if (msg == 3 || msg == 1) {
        old = s->cursor;
        mp_screen_set_selection(s, mp_screen_previous_selectable(s, -1), 0);
        s->cursor = s->focused_item - 1;
        if (s->cursor != old) {
            mp_menu_play_sound(0xB7);
        }
        return 1;
    }
    if (msg == 4 || msg == 2) {
        old = s->cursor;
        mp_screen_set_selection(s, mp_screen_next_selectable(s, -1), 0);
        s->cursor = s->focused_item - 1;
        if (s->cursor != old) {
            mp_menu_play_sound(0xB7);
        }
        return 1;
    }
    v = s->focused_item;
    if (v != -1) {
        mp_screen_set_hint(s, s->items[v]->vt->get_hint(s->items[v]));
    } else {
        mp_screen_set_hint(s, 0xFFFFFFFF);
    }
    return mp_screen_input_selected_widget_ntsc(s, msg) != 0;
}
