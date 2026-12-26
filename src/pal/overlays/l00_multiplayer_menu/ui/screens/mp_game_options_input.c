/* cflags: -fno-gcse */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    void (*x24)(Widget *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*get_hint)(Widget *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(Widget *);
    s32 (*x90)(Widget *);
    s32 (*x94)(Widget *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(Widget *, s32);
    s32 (*xA8)(Widget *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(Widget *);
    u8 padC4[0xD4 - 0xC4];
    void (*xD4)(Widget *, s32);
    s32 (*xD8)(Widget *);
    s32 (*xDC)(Widget *);
} WidgetVtable;

struct Widget {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x58 - 8];
    WidgetVtable *vt;
};

typedef struct MpGameOptions {
    u8 pad0[0xB0];
    Widget *w[(0x230 - 0xB0) / 4];
    s32 focused_item;
    u8 pad234[0x240 - 0x234];
    s32 element_id_base;
    u8 pad244[0x2A0 - 0x244];
    u8 toggle_flags[0x14];
    u8 team_flags[4];
    u8 x2B8;
} MpGameOptions;

typedef struct MenuManager {
    u8 pad0[0x118];
    s32 next_screen;
} MenuManager;

#define W(off) (self->w[((off) - 0xB0) / 4])
#define CALL(off, f) (W(off)->vt->f(W(off)))

extern s32 mp_menu_manager;
extern u8 language_setting[];

extern s32 gui_element_set_size_level(s32, f32, f32);
extern s32 mp_screen_input_selected_widget(MpGameOptions *, s32);
extern void mp_screen_set_hint(MpGameOptions *, u32);
extern void mp_menu_play_sound(s32);
extern s32 mp_map_index_by_level(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00769E58(s32);
extern void mp_menu_show_four_toggle_screen(s32, s32 *, s32);
extern void mp_menu_show_eight_toggle_screen(s32, void *, s32);
extern void mp_game_options_set_rows(MpGameOptions *);
extern void mp_game_options_update_map_preview(MpGameOptions *);
extern void mp_game_options_update_option_state(MpGameOptions *);
extern void mp_game_options_apply(MpGameOptions *);

s32 mp_game_options_input(MpGameOptions *self, s32 arg1)
{
    s32 result = 0;
    MenuManager *g = (MenuManager *)mp_menu_manager;
    s32 a, b, c, t;
    s32 i, k, m;
    f32 sc;
    Widget *w;
    s32 d;

    a = CALL(0x130, x90);
    b = CALL(0x130, x8C);
    c = CALL(0x130, x94);
    t = self->element_id_base;
    mp_menu_scrollbar_place(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (language_setting[0] == 5) {
        sc = 1.0f;
        for (i = 0; i < 10; i++) {
            gui_element_set_size_level(self->element_id_base | (0x48 - i), sc, sc);
            gui_element_set_size_level(self->element_id_base | (0x3E - i), sc, sc);
        }
        k = CALL(0x130, x90);
        if (k < 5) {
            sc = 0.9f;
            gui_element_set_size_level(self->element_id_base | (k + 0x44), sc, sc);
            gui_element_set_size_level(self->element_id_base | (k + 0x3A), sc, sc);
        }
        if (k < 7) {
            sc = 0.8f;
            gui_element_set_size_level(self->element_id_base | (k + 0x42), sc, sc);
            gui_element_set_size_level(self->element_id_base | (k + 0x38), sc, sc);
        }
    } else if (language_setting[0] == 3) {
        sc = 1.0f;
        for (i = 0; i < 10; i++) {
            gui_element_set_size_level(self->element_id_base | (0x48 - i), sc, sc);
            gui_element_set_size_level(self->element_id_base | (0x3E - i), sc, sc);
        }
        if (CALL(0xB8, xA8) == 0) {
            k = CALL(0x130, x90);
            m = k + CALL(0x130, x8C) - 1;
            if (k < 0xD && m >= 0xC) {
                sc = 0.9f;
                gui_element_set_size_level(self->element_id_base | (k + 0x3C), sc, sc);
                gui_element_set_size_level(self->element_id_base | (k + 0x32), sc, sc);
            }
            if (k < 0xE && m >= 0xD) {
                sc = 0.9f;
                gui_element_set_size_level(self->element_id_base | (k + 0x3B), sc, sc);
                gui_element_set_size_level(self->element_id_base | (k + 0x31), sc, sc);
            }
        }
    }

    if (CALL(0xC8, xA8) == 0) {
        W(0x138)->vt->set_state(W(0x138), 3, 0);
    } else {
        W(0x138)->vt->set_state(W(0x138), 4, 0);
    }
    if (W(0xC8)->x4 != 3) {
        self->x2B8 = CALL(0xC8, xA8) != 0;
    }
    if (CALL(0xBC, xA8) == mp_map_index_by_level(0x29) || CALL(0xBC, xA8) == mp_map_index_by_level(0x30)) {
        if (self->focused_item == 6) {
            if (arg1 == 7 || arg1 == 3 || arg1 == 4) {
                result = 1;
            }
        }
    }

    if (CALL(0xB8, xA8) == 0) {
        if (CALL(0xF0, xA8) == 1) {
            W(0xE0)->vt->x24(W(0xE0), 3, 0);
            W(0xDC)->vt->x24(W(0xDC), 0, 0);
            W(0xE4)->vt->x24(W(0xE4), 0, 0);
        } else if (CALL(0xF0, xA8) == 2) {
            W(0xE0)->vt->x24(W(0xE0), 3, 0);
            W(0xDC)->vt->x24(W(0xDC), 3, 0);
            W(0xE4)->vt->x24(W(0xE4), 3, 0);
        } else {
            W(0xE0)->vt->x24(W(0xE0), 0, 0);
            W(0xDC)->vt->x24(W(0xDC), 0, 0);
            W(0xE4)->vt->x24(W(0xE4), 0, 0);
        }
    }

    if (result == 0) {
        result = mp_screen_input_selected_widget(self, arg1);
    }

    w = NULL;
    d = 0;
    if (CALL(0xB8, xA8) == 0) {
        w = W(0xE0);
        d = 0x46;
    } else if (CALL(0xB8, xA8) == 1) {
        w = W(0x110);
        d = 0x3C;
    } else if (CALL(0xB8, xA8) == 2) {
        w = W(0x124);
        d = 0xA;
    } else if (CALL(0xB8, xA8) == 3) {
        w = W(0x100);
        d = 3;
    } else if (CALL(0xB8, xA8) == 4) {
        w = W(0xF4);
        d = 0xA;
    }

    if (w != NULL) {
        if (CALL(0xC0, xDC) != 0) {
            if (CALL(0xC0, xD8) == 0 && w->vt->xD8(w) == 0) {
                w->vt->xD4(w, d);
            }
        } else if (w->vt->xDC(w) != 0) {
            if (w->vt->xD8(w) == 0 && CALL(0xC0, xD8) == 0) {
                W(0xC0)->vt->xD4(W(0xC0), 0x14);
            }
        } else if (CALL(0xC0, xD8) == 0 && w->vt->xD8(w) == 0) {
            W(0xC0)->vt->xD4(W(0xC0), 0x14);
        }
    }

    if (CALL(0xB8, xA8) == 4) {
        if (CALL(0xF8, xC0) != 0) {
            if (CALL(0xF8, xA8) == 1) {
                W(0xF4)->vt->xD4(W(0xF4), 0);
            }
        } else if (CALL(0xF4, xD8) != 0) {
            W(0xF8)->vt->xA4(W(0xF8), 0);
        }
    }

    if (CALL(0xB8, xC0) != 0) {
        mp_game_options_set_rows(self);
    }
    if (CALL(0xBC, xC0) != 0) {
        mp_game_options_update_map_preview(self);
    }
    mp_game_options_update_option_state(self);

    if (arg1 == 5) {
        mp_menu_play_sound(0x10);
        result = 1;
        g->next_screen = 0x1A;
    } else if (arg1 == 7 && self->focused_item == 0x21) {
        mp_menu_play_sound(0x53);
        mp_menu_show_eight_toggle_screen(mp_menu_manager, self->toggle_flags, 0);
    } else if (arg1 == 7 && self->focused_item == 0x22) {
        s32 buf[4];
        s32 *p = func_L00_00769E58(CALL(0xBC, xA8));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = self->team_flags[j] == 1;
            }
        }
        mp_menu_play_sound(0x54);
        mp_menu_show_four_toggle_screen(mp_menu_manager, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                self->team_flags[j2] = buf[j2] == 1;
            }
        }
    } else if (arg1 == 6 || (arg1 == 7 && self->focused_item == 0x23)) {
        mp_menu_play_sound(0x11);
        result = 1;
        mp_game_options_apply(self);
        g->next_screen = 0x19;
    }

    if (self->focused_item != -1) {
        mp_screen_set_hint(self, self->w[self->focused_item]->vt->get_hint(self->w[self->focused_item]));
    } else {
        mp_screen_set_hint(self, 0xFFFFFFFF);
    }
    return result;
}
