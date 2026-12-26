#include "common.h"
#include "names/pal/levels.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0xA4];
    void (*set_selected)(Widget *, s32);
    s32 (*get_selected)(Widget *);
    u8 padAC[0xD4 - 0xAC];
    void (*set_value)(Widget *, s32);
} WidgetMethods;
struct Widget {
    u8 pad0[0x58];
    WidgetMethods *vtable;
};

typedef struct {
    u8 pad0[0xBC];
    Widget *mode_selector;
    Widget *map_selector;
    Widget *xC4;
    Widget *xC8;
    Widget *xCC;
    Widget *xD0;
    Widget *xD4;
    Widget *xD8;
    Widget *xDC;
    Widget *xE0;
    Widget *xE4;
    Widget *xE8;
    Widget *xEC;
    Widget *xF0;
    Widget *xF4;
    Widget *xF8;
    Widget *xFC;
    Widget *x100;
    Widget *x104;
    Widget *x108;
    Widget *x10C;
    Widget *x110;
    Widget *x114;
    Widget *x118;
    Widget *x11C;
    Widget *x120;
    Widget *x124;
    Widget *x128;
    Widget *x12C;
    Widget *x130;
    Widget *x134;
    u8 pad138[0x735 - 0x138];
    u8 x735;
    u8 x736;
    u8 x737;
    u8 x738;
    u8 x739;
    u8 x73A;
    u8 x73B;
    u8 x73C;
    u8 pad73D[0x73F - 0x73D];
    u8 x73F;
    u8 x740;
    u8 x741;
    u8 x742;
    u8 x743;
    u8 x744;
    u8 x745;
    u8 x746;
    u8 x747;
    u8 x748[4];
    u8 x74C;
} CreateGameMenu;

extern s32 mp_game_setting_index(s32);
extern s32 mp_game_setting_value_get(s32 *, s32);
extern s32 mp_map_index_by_level(s32);
extern s32 func_L00_00764E48(s32);

/* Read values from ws through `mp_game_setting_value_get` into the widgets of p by mode, then into its flag bytes. */
void create_game_menu_load_settings(CreateGameMenu *p, s32 *ws) {
    s32 v;
    s32 i;
    s32 *list;

    v = mp_game_setting_value_get(ws, mp_game_setting_index(0x5));
    if (v == 0) {
        p->mode_selector->vtable->set_selected(p->mode_selector, 0);
        p->xE4->vtable->set_value(p->xE4, mp_game_setting_value_get(ws, mp_game_setting_index(0x40)) * 5 + 5);
        p->xE8->vtable->set_value(p->xE8, mp_game_setting_value_get(ws, mp_game_setting_index(0x8)));
        p->xEC->vtable->set_value(p->xEC, mp_game_setting_value_get(ws, mp_game_setting_index(0x9)));
        p->xF0->vtable->set_value(p->xF0, mp_game_setting_value_get(ws, mp_game_setting_index(0xA)));
        p->xF4->vtable->set_selected(p->xF4, mp_game_setting_value_get(ws, mp_game_setting_index(0x3D)) == 0);
        if (mp_game_setting_value_get(ws, mp_game_setting_index(0x31)) != 0) {
            p->xF8->vtable->set_selected(p->xF8, mp_game_setting_value_get(ws, mp_game_setting_index(0x37)) != 0 ? 1 : 2);
        } else {
            p->xF8->vtable->set_selected(p->xF8, 0);
        }
    } else if (v == 3) {
        p->mode_selector->vtable->set_selected(p->mode_selector, 1);
        p->x118->vtable->set_value(p->x118, mp_game_setting_value_get(ws, mp_game_setting_index(0x8)));
        p->x11C->vtable->set_value(p->x11C, mp_game_setting_value_get(ws, mp_game_setting_index(0x9)));
        p->x120->vtable->set_selected(p->x120, mp_game_setting_value_get(ws, mp_game_setting_index(0x36)) != 0);
        p->x124->vtable->set_selected(p->x124, mp_game_setting_value_get(ws, mp_game_setting_index(0x39)) != 0);
        p->x128->vtable->set_value(p->x128, mp_game_setting_value_get(ws, mp_game_setting_index(0xA)));
    } else if (v == 4) {
        p->mode_selector->vtable->set_selected(p->mode_selector, 2);
        p->x12C->vtable->set_value(p->x12C, mp_game_setting_value_get(ws, mp_game_setting_index(0x8)));
        p->x134->vtable->set_selected(p->x134, mp_game_setting_value_get(ws, mp_game_setting_index(0x9)) / 2);
        p->x130->vtable->set_selected(p->x130, mp_game_setting_value_get(ws, mp_game_setting_index(0x3F)));
    } else if (v == 1) {
        p->mode_selector->vtable->set_selected(p->mode_selector, 3);
        p->x108->vtable->set_value(p->x108, mp_game_setting_value_get(ws, mp_game_setting_index(0x8)));
        p->x10C->vtable->set_selected(p->x10C, mp_game_setting_value_get(ws, mp_game_setting_index(0x9)) != 0);
        p->x110->vtable->set_selected(p->x110, mp_game_setting_value_get(ws, mp_game_setting_index(0xA)) != 0);
        p->x114->vtable->set_selected(p->x114, mp_game_setting_value_get(ws, mp_game_setting_index(0x3E)) != 0);
    } else if (v == 2) {
        p->mode_selector->vtable->set_selected(p->mode_selector, 4);
        p->xFC->vtable->set_value(p->xFC, mp_game_setting_value_get(ws, mp_game_setting_index(0x8)));
        p->x104->vtable->set_selected(p->x104, mp_game_setting_value_get(ws, mp_game_setting_index(0xA)) != 0);
    }
    v = mp_game_setting_value_get(ws, mp_game_setting_index(0x3));
    p->map_selector->vtable->set_selected(p->map_selector, mp_map_index_by_level(v));
    p->xC8->vtable->set_value(p->xC8, mp_game_setting_value_get(ws, mp_game_setting_index(0x43)) * 5);
    p->xCC->vtable->set_selected(p->xCC, mp_game_setting_value_get(ws, mp_game_setting_index(0x42)));
    p->xD4->vtable->set_selected(p->xD4, mp_game_setting_value_get(ws, mp_game_setting_index(0x3B)) != 0);
    if (mp_game_setting_value_get(ws, mp_game_setting_index(0x3C)) != 0) {
        p->xD4->vtable->set_selected(p->xD4, 2);
    }
    p->xD8->vtable->set_selected(p->xD8, mp_game_setting_value_get(ws, mp_game_setting_index(0x33)) != 0);
    p->xDC->vtable->set_selected(p->xDC, mp_game_setting_value_get(ws, mp_game_setting_index(0x35)) != 0);
    p->xE0->vtable->set_selected(p->xE0, mp_game_setting_value_get(ws, mp_game_setting_index(0x34)) != 0);
    p->x735 = mp_game_setting_value_get(ws, mp_game_setting_index(0x11)) != 0;
    p->x736 = mp_game_setting_value_get(ws, mp_game_setting_index(0x12)) != 0;
    p->x737 = mp_game_setting_value_get(ws, mp_game_setting_index(0x13)) != 0;
    p->x738 = mp_game_setting_value_get(ws, mp_game_setting_index(0x14)) != 0;
    p->x739 = mp_game_setting_value_get(ws, mp_game_setting_index(0x15)) != 0;
    p->x73A = mp_game_setting_value_get(ws, mp_game_setting_index(0x16)) != 0;
    p->x73B = mp_game_setting_value_get(ws, mp_game_setting_index(0x17)) != 0;
    p->x73C = mp_game_setting_value_get(ws, mp_game_setting_index(0x18)) != 0;
    p->x73F = mp_game_setting_value_get(ws, mp_game_setting_index(0x19)) != 0;
    p->x740 = mp_game_setting_value_get(ws, mp_game_setting_index(0x1A)) != 0;
    p->x741 = mp_game_setting_value_get(ws, mp_game_setting_index(0x1B)) != 0;
    p->x742 = mp_game_setting_value_get(ws, mp_game_setting_index(0x1C)) != 0;
    p->x743 = mp_game_setting_value_get(ws, mp_game_setting_index(0x1D)) != 0;
    p->x744 = mp_game_setting_value_get(ws, mp_game_setting_index(0x1F)) != 0;
    p->x745 = mp_game_setting_value_get(ws, mp_game_setting_index(0x20)) != 0;
    p->x746 = mp_game_setting_value_get(ws, mp_game_setting_index(0x21)) != 0;
    p->x747 = mp_game_setting_value_get(ws, mp_game_setting_index(0x22)) != 0;
    p->xD0->vtable->set_selected(p->xD0, mp_game_setting_value_get(ws, mp_game_setting_index(0x2A)) != 0);
    p->x74C = p->xD0->vtable->get_selected(p->xD0) != 0;
    p->x748[0] = mp_game_setting_value_get(ws, mp_game_setting_index(0xD)) != 0;
    p->x748[1] = mp_game_setting_value_get(ws, mp_game_setting_index(0xB)) != 0;
    p->x748[2] = mp_game_setting_value_get(ws, mp_game_setting_index(0xC)) != 0;
    p->x748[3] = mp_game_setting_value_get(ws, mp_game_setting_index(0xE)) != 0;
    list = (s32 *)func_L00_00764E48(p->map_selector->vtable->get_selected(p->map_selector));
    for (i = 0; i < 4; i++) {
        if (list[i] == 0) {
            p->x748[i] = 1;
        }
    }
}
