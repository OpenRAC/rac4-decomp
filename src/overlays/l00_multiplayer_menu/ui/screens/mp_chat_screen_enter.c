#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0x1C];
    void (*update)(Widget *);
    s32 (*set_state)(Widget *, s32, s32);
    s32 (*notify_state)(Widget *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*set_size)(Widget *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    char *(*get_text)(Widget *);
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
    Widget *xE0;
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
    Widget *text_entry_screen;
} MpMenuManager;

extern s32 gui_element_get_position_level(s32 handle, float *a, float *b);
extern s32 func_L00_0069D028(s32, s32);
extern void *mp_unread_message_icon_set(void *arg0);
extern void *mp_unread_message_label_set(void *arg0);
extern s32 mp_clan_channel_create(void);
extern void mp_screen_start_widgets(void *menu);
extern void mp_screen_setup_frame(void *arg0, s32 arg1, u32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void mp_chat_screen_setup_widgets(void *arg0);
extern void mp_keyboard_set_position(void *arg0, f32 x, f32 y);
extern void mp_keyboard_set_buffer(void *self, char *a1);
extern void mp_keyboard_clear(void *arg0);
extern s32 mp_menu_play_sound(s32);

extern u8 language_setting[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern MpMenuManager *mp_menu_manager;

// Builds the menu page: resets the labels and widgets, lends the stored player the page's settings and shows the preview.
void mp_chat_screen_enter(ChatScreen *p) {
    f32 x;
    f32 y;

    mp_screen_setup_frame(p, 0x2A, 0xFFFFFFFF);
    mp_screen_set_image(p, 0x46, 1, 0x26, 0x25);
    func_L00_0069D028(p->gui_id_base | 0x2E, 0);
    func_L00_0069D028(p->gui_id_base | 0x2D, 0);
    func_L00_0069D028(p->gui_id_base | 0x1E, 0);
    func_L00_0069D028(p->gui_id_base | 0x1F, 0);
    func_L00_0069D028(p->gui_id_base | 0x1D, 0);
    func_L00_0069D028(p->gui_id_base | 0xB, 0);
    func_L00_0069D028(p->gui_id_base | 0xC, 0);
    func_L00_0069D028(p->gui_id_base | 0xA, 0);
    mp_screen_start_widgets(p);
    mp_menu_play_sound(0xAC);
    p->xB0->vtable->set_state(p->xB0, 1, 0);
    p->xB4->vtable->set_state(p->xB4, 1, 0);
    p->xC8->vtable->set_state(p->xC8, 2, 0);
    p->xCC->vtable->set_state(p->xCC, 2, 0);
    p->xD0->vtable->notify_state(p->xD0, 4, 0);
    p->xD4->vtable->notify_state(p->xD4, 4, 0);
    p->xD8->vtable->set_state(p->xD8, 2, 0);
    if (language_setting[0] == 5) {
        p->xE4->vtable->set_size(p->xE4, 0.9f, 0.9f);
    }
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_icon_set(p->xB4);
    mp_unread_message_label_set(0);
    p->text_entry = mp_menu_manager->text_entry_screen;
    p->x2874 = p->text_entry->xA8;
    p->x2875 = p->text_entry->xA9;
    p->x2878 = p->text_entry->x250;
    p->x287C = p->text_entry->x254;
    p->text_entry->xA8 = p->xA8;
    {
        u8 t = p->xA9;
        p->text_entry->xA9 = t;
    }
    p->text_entry->x264 = 0;
    p->text_entry->vtable->enter(p->text_entry);
    gui_element_get_position_level(p->gui_id_base | 2, &x, &y);
    mp_keyboard_set_position(p->text_entry, x, y);
    mp_keyboard_set_buffer(p->text_entry, p->xD4->vtable->get_text(p->xD4));
    p->text_entry->x350 = 0x3F;
    mp_keyboard_clear(p->text_entry);
    p->typing = 0;
    p->x2881 = 0;
    p->text_entry->vtable->update(p->text_entry);
    mp_clan_channel_create();
    mp_chat_screen_setup_widgets(p);
    p->x2882 = 0;
}
