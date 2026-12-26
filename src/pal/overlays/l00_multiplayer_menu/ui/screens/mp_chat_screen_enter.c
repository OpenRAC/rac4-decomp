#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x1C];
    void (*update)(Widget *);
    void (*set_state)(Widget *, s32, s32);
    void (*notify_state)(Widget *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*set_size)(Widget *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    s32 (*get_text)(Widget *);
    u8 padF8[0x13C - 0xF8];
    void (*enter)(Widget *);
} WidgetMethods;
struct Widget {
    u8 pad0[0x58];
    WidgetMethods *vtable;
    u8 pad5C[0xA8 - 0x5C];
    u8 xA8;
    u8 xA9;
    u8 padAA[0x250 - 0xAA];
    s32 x250;
    s32 x254;
    u8 pad258[0x264 - 0x258];
    u8 x264;
    u8 pad265[0x350 - 0x265];
    s32 x350;
};

typedef struct {
    u8 pad0[0xA8];
    u8 xA8;
    u8 xA9;
    u8 padAA[0xB0 - 0xAA];
    Widget *xB0;
    Widget *xB4;
    u8 padB8[0xC8 - 0xB8];
    Widget *xC8;
    Widget *xCC;
    Widget *xD0;
    Widget *xD4;
    Widget *xD8;
    u8 padDC[0xE4 - 0xDC];
    Widget *xE4;
    u8 padE8[0x240 - 0xE8];
    s32 gui_id_base;
    u8 pad244[0x2870 - 0x244];
    Widget *text_entry;
    u8 x2874;
    u8 x2875;
    u8 pad2876[2];
    s32 x2878;
    s32 x287C;
    u8 typing;
    u8 x2881;
    u8 x2882;
} ChatScreen;

typedef struct {
    u8 pad0[0xB4];
    Widget *xB4;
} Ctx;

extern u8 game_settings[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern Ctx *mp_menu_manager;

extern void mp_screen_setup_frame_pal(ChatScreen *, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(ChatScreen *);
extern void mp_menu_play_sound(s32 id);
extern void mp_unread_message_icon_set(Widget *);
extern s32 mp_unread_message_label_set(Widget *);
extern void gui_element_get_position_level_pal(s32, f32 *, f32 *);
extern void mp_keyboard_set_position(Widget *, f32, f32);
extern void mp_keyboard_set_buffer_pal(Widget *, s32);
extern void mp_keyboard_clear(Widget *);
extern void mp_clan_channel_create(void);
extern void mp_chat_screen_setup_widgets(ChatScreen *);

void mp_chat_screen_enter(ChatScreen *p) {
    f32 x;
    f32 y;
    Widget *q;

    mp_screen_setup_frame_pal(p, 0x2A, 0xFFFFFFFF);
    if (game_settings[0xBD] == 4) {
        mp_gui_element_move_by(p->gui_id_base | 0x2C, -0.01f, 0.0f);
    }
    mp_screen_set_image(p, 0x46, 1, 0x26, 0x25);
    gui_element_set_visible(p->gui_id_base | 0x2E, 0);
    gui_element_set_visible(p->gui_id_base | 0x2D, 0);
    gui_element_set_visible(p->gui_id_base | 0x1E, 0);
    gui_element_set_visible(p->gui_id_base | 0x1F, 0);
    gui_element_set_visible(p->gui_id_base | 0x1D, 0);
    gui_element_set_visible(p->gui_id_base | 0xB, 0);
    gui_element_set_visible(p->gui_id_base | 0xC, 0);
    gui_element_set_visible(p->gui_id_base | 0xA, 0);
    mp_screen_start_widgets(p);
    mp_menu_play_sound(0xAC);
    p->xB0->vtable->set_state(p->xB0, 1, 0);
    p->xB4->vtable->set_state(p->xB4, 1, 0);
    p->xC8->vtable->set_state(p->xC8, 2, 0);
    p->xCC->vtable->set_state(p->xCC, 2, 0);
    p->xD0->vtable->notify_state(p->xD0, 4, 0);
    p->xD4->vtable->notify_state(p->xD4, 4, 0);
    p->xD8->vtable->set_state(p->xD8, 2, 0);
    if (game_settings[0xBD] == 5) {
        p->xE4->vtable->set_size(p->xE4, 0.9f, 0.9f);
    } else if (game_settings[0xBD] == 3) {
        p->xE4->vtable->set_size(p->xE4, 0.9f, 0.9f);
    }
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set(p->xB4);
    mp_unread_message_label_set(NULL);
    q = mp_menu_manager->xB4;
    p->text_entry = q;
    p->x2874 = q->xA8;
    p->x2875 = q->xA9;
    p->x2878 = q->x250;
    p->x287C = q->x254;
    q->xA8 = p->xA8;
    {
        u8 b = p->xA9;
        p->text_entry->xA9 = b;
    }
    p->text_entry->x264 = 0;
    p->text_entry->vtable->enter(p->text_entry);
    gui_element_get_position_level_pal(p->gui_id_base | 2, &x, &y);
    mp_keyboard_set_position(p->text_entry, x, y);
    mp_keyboard_set_buffer_pal(p->text_entry, p->xD4->vtable->get_text(p->xD4));
    p->text_entry->x350 = 0x3F;
    mp_keyboard_clear(p->text_entry);
    p->typing = 0;
    p->x2881 = 0;
    p->text_entry->vtable->update(p->text_entry);
    mp_clan_channel_create();
    mp_chat_screen_setup_widgets(p);
    p->x2882 = 0;
}
