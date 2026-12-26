#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*set_scale)(Widget *, f32, f32);
    u8 pad4C[0x7C - 0x4C];
    void (*x7C)(Widget *);
    u8 pad80[0xA0 - 0x80];
    void (*xA0)(Widget *, s32);
    u8 padA4[0xE4 - 0xA4];
    void (*xE4)(Widget *);
    void (*xE8)(Widget *, s32);
} WidgetVtable;
struct Widget {
    u8 pad0[0x58];
    WidgetVtable *vtable;
};

typedef struct {
    u8 pad0[0xB0];
    Widget *unread_message_icon;
    Widget *unread_message_label;
    Widget *xB8;
    u8 padBC[0xC0 - 0xBC];
    Widget *xC0;
    u8 padC4[0xCC - 0xC4];
    Widget *xCC;
    u8 padD0[0xD4 - 0xD0];
    Widget *stat_fields[11];
    Widget *x100;
    Widget *x104;
    u8 pad108[0x10C - 0x108];
    Widget *x10C;
    Widget *x110;
    u8 pad114[0x240 - 0x114];
    s32 element_id_base;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} IgnoreMenu;

typedef struct {
    s32 x0;
    u8 pad4[0x14];
} ListedPlayer;

extern u8 language_setting[];
extern u8 mp_message_prompt_dispatch_enabled;
extern u8 mp_message_deferred_dispatch_enabled;
extern ListedPlayer D_001E0CF0[];

extern void mp_screen_setup_frame_pal(IgnoreMenu *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(IgnoreMenu *);
extern s32 text_get(s32);
extern s32 mp_unread_message_icon_set(Widget *);
extern void mp_unread_message_label_set(Widget *);
extern void ignore_menu_clear_details(IgnoreMenu *);

/* Opens the ignore list screen: sets its title and tabs, hides unused elements, clears the
   player details and makes the list reload. */
void ignore_menu_open(IgnoreMenu *menu) {
    s32 i;
    s32 j;
    u32 t;
    s32 found;
    f32 k;

    mp_screen_setup_frame_pal(menu, 0x36, 0xFFFFFFFF);
    mp_screen_set_image(menu, 2, 1, 0x32, 0x33);
    mp_screen_set_image(menu, 3, 2, 3, 4);
    gui_element_set_visible(menu->element_id_base | 0x23, 0);
    gui_element_set_visible(menu->element_id_base | 0x24, 0);
    gui_element_set_visible(menu->element_id_base | 0x22, 0);
    menu->xB8->vtable->set_state(menu->xB8, 1, 0);
    if (language_setting[0] == 3) {
        k = 0.9f;
        menu->x10C->vtable->set_scale(menu->x10C, k, k);
        menu->x110->vtable->set_scale(menu->x110, k, k);
    } else if (language_setting[0] == 5) {
        menu->x110->vtable->xE8(menu->x110, text_get(0x23C1));
    } else if (language_setting[0] == 2 || language_setting[0] == 4) {
        menu->x100->vtable->set_state(menu->x100, 1, 0);
    }
    mp_screen_start_widgets(menu);
    menu->xC0->vtable->x7C(menu->xC0);
    menu->xC0->vtable->set_state(menu->xC0, 3, 0);
    menu->xC0->vtable->xA0(menu->xC0, 1);
    for (i = 0; i < 11; i++) {
        menu->stat_fields[i]->vtable->xE4(menu->stat_fields[i]);
    }
    menu->x104->vtable->set_state(menu->x104, 1, 0);
    found = 0;
    for (j = 0; !found && j < 11; j++) {
        t = (u32)~D_001E0CF0[j].x0 >> 31;
        t |= found;
        found = t != 0;
    }
    if (found) {
        menu->xCC->vtable->set_state(menu->xCC, 4, 0);
    } else {
        menu->xCC->vtable->set_state(menu->xCC, 3, 0);
    }
    ignore_menu_clear_details(menu);
    menu->unread_message_label->vtable->set_state(menu->unread_message_label, 1, 0);
    menu->unread_message_icon->vtable->set_state(menu->unread_message_icon, 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(menu->unread_message_label);
    mp_unread_message_icon_set(menu->unread_message_icon);
    menu->x260 = -1;
}
