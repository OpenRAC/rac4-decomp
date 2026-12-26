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
    void (*set_text)(Widget *, void *);
} WidgetVtbl;

struct Widget {
    u8 _p0[0x58];
    WidgetVtbl *vt;
};

typedef struct EightToggleScreen {
    u8 _p0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 _p234[0x260 - 0x234];
    u8 flags[0x14];
    s32 cursor;
    u8 x278;
} EightToggleScreen;

typedef struct MenuManager {
    u8 _p0[0x118];
    s32 x118;
} MenuManager;

extern MenuManager *mp_menu_manager;

extern void *mp_eight_toggle_screen_string(s32);
extern s32 mp_eight_toggle_screen_flag_index(s32);
extern s32 mp_menu_play_sound(s32);
extern s32 mp_screen_set_selection(EightToggleScreen *, s32, s32);
extern s32 mp_screen_input_selected_widget_ntsc(EightToggleScreen *, s32);
extern void mp_screen_set_hint(EightToggleScreen *, u32);

/* Grid menu handler: msg 5/6 leave, 7 toggles the selected slot and recolours the 8 items, 3/4/1/2 move the cursor, others go to `mp_screen_input_selected_widget_ntsc`. */
s32 mp_eight_toggle_screen_input(EightToggleScreen *s, s32 msg)
{
    s32 i;
    s32 v;

    s->items[0]->vt->set_text(s->items[0], mp_eight_toggle_screen_string(s->cursor));
    if (msg == 5 || msg == 6) {
        if (msg == 5) {
            s->x278 = 1;
        }
        mp_menu_play_sound(0xB4);
        mp_menu_manager->x118 = 0x2A;
        return 1;
    }
    if (msg == 7) {
        mp_menu_play_sound(0xB2);
        s->flags[mp_eight_toggle_screen_flag_index(s->cursor)] = s->flags[mp_eight_toggle_screen_flag_index(s->cursor)] ^ 1;
        for (i = 0; i < 8; i++) {
            if (s->flags[mp_eight_toggle_screen_flag_index(i)] != 0) {
                s->items[i + 1]->vt->set_color(s->items[i + 1], 0x70B6AB9E);
            } else {
                s->items[i + 1]->vt->set_color(s->items[i + 1], 0x80404040);
            }
        }
        return 1;
    }
    if (msg == 3) {
        if (s->cursor == 0) {
            s->cursor = 3;
        } else if (s->cursor == 4) {
            s->cursor = 7;
        } else {
            s->cursor = s->cursor - 1;
        }
        mp_screen_set_selection(s, s->cursor + 1, 0);
        mp_menu_play_sound(0xB3);
        return 1;
    }
    if (msg == 4) {
        if (s->cursor == 3) {
            s->cursor = 0;
        } else if (s->cursor == 7) {
            s->cursor = 4;
        } else {
            s->cursor = s->cursor + 1;
        }
        mp_screen_set_selection(s, s->cursor + 1, 0);
        mp_menu_play_sound(0xB3);
        return 1;
    }
    if (msg == 1 || msg == 2) {
        s->cursor = (s->cursor + 4) % 8;
        mp_screen_set_selection(s, s->cursor + 1, 0);
        mp_menu_play_sound(0xB3);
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
