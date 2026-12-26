#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x20];
    s32 (*set_state)(Widget *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(Widget *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*set_options)(Widget *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(Widget *, s32);
    u8 padA4[0xD4 - 0xA4];
    void (*xD4)(Widget *, s32);
} WidgetVtable;
struct Widget {
    u8 pad0[0x58];
    WidgetVtable *vtable;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    Widget *unread_message_icon;
    Widget *unread_message_label;
    Widget *xB8;
    Widget *xBC;
    Widget *xC0;
    Widget *xC4;
    Widget *xC8;
    Widget *xCC;
    Widget *xD0;
    Widget *xD4;
    Widget *xD8;
    Widget *xDC;
    Widget *two_choice_item;
    Widget *xE4;
    Widget *xE8;
    Widget *xEC;
    Widget *xF0;
    u8 padF4[0x240 - 0xF4];
    s32 element_id_base;
    u8 pad244[0x26C - 0x244];
    s32 x26C;
    s32 x270;
    u8 pad274[0x6E0 - 0x274];
    s32 x6E0;
    u8 pad6E4[0x2AE8 - 0x6E4];
    u8 x2AE8;
} MpMainMenu;

typedef struct Cfg {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x167E - 0x38];
    u8 x167E;
} Cfg;

typedef struct {
    u8 pad0[0x60];
    s32 x60;
} Glob;

extern Cfg online_session_state_pal;
extern Glob *mp_menu_manager;
extern u8 mp_message_prompt_dispatch_enabled;
extern u8 mp_message_deferred_dispatch_enabled;

extern void mp_screen_setup_frame_pal(MpMainMenu *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(MpMainMenu *);
extern s32 text_get(s32);
extern void mp_unread_message_icon_set(Widget *);
extern void mp_unread_message_label_set(Widget *);

/* Opens a menu screen: sets the title and three footer prompts, puts its rows in their starting
   state and fills a two-choice item. */
void mp_main_menu_open(MpMainMenu *menu) {
    Pair choices;
    Pair choices_init;

    mp_screen_setup_frame_pal(menu, 0x27, 0xFFFFFFFF);
    menu->xB8->vtable->set_state(menu->xB8, 4, 0);
    menu->xBC->vtable->set_state(menu->xBC, 4, 0);
    menu->xC0->vtable->set_state(menu->xC0, 4, 0);
    menu->xC4->vtable->set_state(menu->xC4, 4, 0);
    menu->xC8->vtable->set_state(menu->xC8, 4, 0);
    menu->xCC->vtable->set_state(menu->xCC, 4, 0);
    if (online_session_state_pal.x167E) {
        menu->xD0->vtable->set_state(menu->xD0, 4, 0);
    } else {
        menu->xD0->vtable->set_state(menu->xD0, 1, 0);
    }
    gui_element_set_visible(menu->element_id_base | 0x37, 0);
    gui_element_set_visible(menu->element_id_base | 7, 0);
    gui_element_set_visible(menu->element_id_base | 8, 0);
    gui_element_set_visible(menu->element_id_base | 6, 0);
    menu->xDC->vtable->set_state(menu->xDC, 2, 0);
    choices_init.a = text_get(0x342D);
    choices_init.b = text_get(0x342E);
    choices = choices_init;
    menu->two_choice_item->vtable->set_options(menu->two_choice_item, 2, &choices);
    menu->two_choice_item->vtable->set_state(menu->two_choice_item, 3, 0);
    menu->two_choice_item->vtable->xA0(menu->two_choice_item, 1);
    menu->two_choice_item->vtable->x54(menu->two_choice_item, 0);
    menu->xE4->vtable->set_state(menu->xE4, 2, 0);
    menu->xE8->vtable->set_state(menu->xE8, 2, 0);
    menu->xEC->vtable->set_state(menu->xEC, 2, 0);
    menu->xF0->vtable->set_state(menu->xF0, 2, 0);
    menu->xD8->vtable->set_state(menu->xD8, 2, 0);
    menu->xD8->vtable->x54(menu->xD8, 0);
    menu->xD4->vtable->xD4(menu->xD4, mp_menu_manager->x60);
    mp_screen_set_image(menu, 0x41, 1, 0x23, 0x24);
    mp_screen_set_image(menu, 0x37, 2, 0x15, 0xFFFFFFFF);
    mp_screen_set_image(menu, 0x42, 3, 0x10, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    menu->x26C = 0;
    menu->x270 = 2;
    menu->x2AE8 = online_session_state_pal.x34 > 0;
    menu->unread_message_label->vtable->set_state(menu->unread_message_label, 1, 0);
    menu->unread_message_icon->vtable->set_state(menu->unread_message_icon, 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set(menu->unread_message_icon);
    mp_unread_message_label_set(menu->unread_message_label);
    menu->x6E0 = -1;
    menu->xA0 = 0x1F;
}
