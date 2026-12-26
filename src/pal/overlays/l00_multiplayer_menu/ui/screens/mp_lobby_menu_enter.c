#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;
typedef struct WidgetVtbl {
    u8 pad0[0x1C];
    void (*f1C)(Widget *);
    void (*setState)(Widget *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    s32 (*get_text)(Widget *);
    u8 padF8[0x13C - 0xF8];
    void (*f13C)(Widget *);
} WidgetVtbl;
struct Widget {
    u8 pad0[0x58];
    WidgetVtbl *vt;
    u8 pad5C[0xA8 - 0x5C];
    u8 xA8;
    u8 xA9;
    u8 padAA[0x250 - 0xAA];
    s32 x250;
    s32 x254;
    u8 pad258[0x350 - 0x258];
    s32 x350;
    u8 pad354[4];
    s32 x358;
};

typedef struct LobbyScreen {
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
    u8 padD8[0x178 - 0xD8];
    Widget *x178;
    Widget *x17C;
    Widget *x180;
    Widget *x184;
    Widget *x188;
    Widget *x18C;
    Widget *x190;
    u8 pad194[0x240 - 0x194];
    s32 element_id_base;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 x261;
    u8 x262;
    u8 x263;
    u8 pad264[0x298 - 0x264];
    u8 x298;
    u8 x299;
    u8 pad29A[0x2A0 - 0x29A];
    s32 x2A0;
    s32 enter_time;
    Widget *keyboard;
    u8 saved_keyboard_a8;
    u8 saved_keyboard_a9;
    u8 pad2AE[2];
    s32 saved_keyboard_250;
    s32 saved_keyboard_254;
    u8 x2B8;
    u8 x2B9;
} LobbyScreen;

typedef struct Ctx {
    u8 pad0[0xB4];
    Widget *keyboard;
} Ctx;

extern u8 language_setting[];
extern s32 level_game_time_pal[];
extern s32 D_0021DE64;
extern struct { Ctx *p; } mp_menu_manager;
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;

extern void mp_screen_setup_frame_pal(LobbyScreen *, s32, u32);
extern void mp_screen_start_widgets(LobbyScreen *);
extern void mp_lobby_menu_clear_chat_list(LobbyScreen *);
extern void mp_screen_set_selection(LobbyScreen *, s32, s32);
extern void mp_lobby_menu_update_status_button(LobbyScreen *);
extern void mp_lobby_menu_refresh_game_info(LobbyScreen *);
extern void mp_lobby_menu_refresh_roster(LobbyScreen *);
extern void music_play_random_in_range(s32, s32, s32);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text_level_pal(s32, char *);
extern s32 gui_element_get_position_level_pal(s32, f32 *, f32 *);
extern void mp_keyboard_set_position(Widget *, f32, f32);
extern void mp_keyboard_set_buffer_pal(Widget *, s32);
extern void mp_keyboard_clear(Widget *);
extern void mp_keyboard_update_key_labels(Widget *);
extern void mp_skill_apply_disconnect_penalty(void);

/* Sets up the lobby page when it opens: sets widget states, clears the flags, fills the game
   info, status button and roster, blanks the row widgets and takes over a shared widget, saving
   its old position fields. */
void mp_lobby_menu_enter(LobbyScreen *page) {
    f32 x;
    f32 y;
    Widget *shared_widget;

    mp_screen_setup_frame_pal(page, 0x23, 0xFFFFFFFF);
    mp_screen_start_widgets(page);
    page->xB0->vt->setState(page->xB0, 1, 0);
    page->xB8->vt->setState(page->xB8, 1, 0);
    page->xBC->vt->setState(page->xBC, 2, 0);
    page->xC0->vt->setState(page->xC0, 2, 0);
    page->xC8->vt->setState(page->xC8, 2, 0);
    page->xCC->vt->setState(page->xCC, 2, 0);
    page->xC4->vt->setState(page->xC4, 2, 0);
    page->x180->vt->setState(page->x180, 2, 0);
    page->x184->vt->setState(page->x184, 2, 0);
    page->x188->vt->setState(page->x188, 2, 0);
    page->x18C->vt->setState(page->x18C, 2, 0);
    page->x190->vt->setState(page->x190, 2, 0);
    page->x178->vt->setState(page->x178, 4, 0);
    page->x17C->vt->setState(page->x17C, 2, 0);
    page->xD0->vt->setState(page->xD0, 2, 0);
    page->xD4->vt->setState(page->xD4, 2, 0);
    page->xB4->vt->setState(page->xB4, 1, 0);
    page->xB0->vt->setState(page->xB0, 1, 0);
    if (language_setting[0] == 3 || language_setting[0] == 5) {
        f32 s = 0.9f;
        page->x180->vt->setScale(page->x180, s, s);
        page->x184->vt->setScale(page->x184, s, s);
        page->x188->vt->setScale(page->x188, s, s);
        page->x18C->vt->setScale(page->x18C, s, s);
        page->x190->vt->setScale(page->x190, s, s);
    }
    mp_lobby_menu_clear_chat_list(page);
    page->x260 = 0;
    page->x261 = 0;
    page->x262 = 0;
    page->x263 = 0;
    page->x298 = 0;
    page->x299 = 0;
    mp_screen_set_selection(page, -1, 0);
    mp_lobby_menu_update_status_button(page);
    mp_lobby_menu_refresh_game_info(page);
    mp_lobby_menu_refresh_roster(page);
    music_play_random_in_range(1, 1, 0x400);
    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 1;
    gui_element_set_visible(page->element_id_base | 0x2, 0);
    gui_element_set_visible(page->element_id_base | 0xF, 0);
    gui_element_set_visible(page->element_id_base | 0xE, 0);
    gui_element_set_visible(page->element_id_base | 0xD, 0);
    gui_element_set_visible(page->element_id_base | 0xC, 0);
    gui_element_set_visible(page->element_id_base | 0xB, 0);
    gui_element_set_visible(page->element_id_base | 0xA, 0);
    gui_element_set_visible(page->element_id_base | 0x9, 0);
    gui_element_set_visible(page->element_id_base | 0x8, 0);
    gui_element_set_visible(page->element_id_base | 0x7, 0);
    gui_element_set_visible(page->element_id_base | 0x6, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x76, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x75, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x74, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x73, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x72, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x71, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x70, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x6F, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x6E, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x6D, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x6A, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x69, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x68, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x67, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x66, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x65, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x64, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x63, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x62, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x61, 0);
    gui_element_set_text_level_pal(page->element_id_base | 0x34, 0);
    page->x2A0 = -1;
    D_0021DE64 = 0;
    page->enter_time = level_game_time_pal[0];
    {
        Ctx *menus = mp_menu_manager.p;
        shared_widget = menus->keyboard;
    }
    page->keyboard = shared_widget;
    page->saved_keyboard_a8 = shared_widget->xA8;
    page->saved_keyboard_a9 = shared_widget->xA9;
    page->saved_keyboard_250 = shared_widget->x250;
    page->saved_keyboard_254 = shared_widget->x254;
    shared_widget->xA8 = page->xA8;
    {
        u8 t = page->xA9;
        page->keyboard->xA9 = t;
    }
    page->keyboard->vt->f13C(page->keyboard);
    gui_element_get_position_level_pal(page->element_id_base | 0x2, &x, &y);
    mp_keyboard_set_position(page->keyboard, x, y);
    mp_keyboard_set_buffer_pal(page->keyboard, page->x178->vt->get_text(page->x178));
    page->keyboard->x350 = 0x3F;
    mp_keyboard_clear(page->keyboard);
    page->x2B8 = 0;
    page->x2B9 = 0;
    if (page->keyboard->x358 & 1) {
        mp_keyboard_update_key_labels(page->keyboard);
    }
    page->keyboard->vt->f1C(page->keyboard);
    mp_skill_apply_disconnect_penalty();
}
