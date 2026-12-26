#include "common.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x44];
    s32 (*get_hint_element)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*get_visible_rows)(VObj *);
    s32 (*get_first_visible)(VObj *);
    s32 (*get_line_count)(VObj *);
    u8 pad98[0xA8 - 0x98];
    s32 (*get_cursor)(VObj *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*get_selected_text)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *widgets[3];
    VObj *invite_list;
    u8 padC0[0x230 - 0xC0];
    s32 focus_slot;
    u8 pad234[0x240 - 0x234];
    s32 widget_id_base;
    u8 pad244[0x264 - 0x244];
    u8 refresh_pending;
    u8 pad265[0x26C - 0x265];
    char new_name[0x10];
    s32 x27C;
    s32 invite_ids[64];
} Menu;

typedef struct {
    u8 pad0[0x14];
    s32 error_code;
    u8 pad18[0x3C - 0x18];
    u8 *clans;
    u8 pad40[0x68 - 0x40];
    u8 *x68;
} Glob;

typedef struct {
    u8 pad0[0x100];
    void *x100;
} Ctx;

extern Glob *mp_session_pal;
extern Ctx *mp_menu_manager;
extern char mp_clan_join_blank_title[];

extern void mp_clan_join_screen_tick_refresh(u8 *);
extern s32 mp_clan_join_screen_check(Menu *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern void mp_clan_join_screen_refresh_invitations(Menu *);
extern s32 mp_screen_input_selected_widget_ntsc(void *, s32);
extern s32 mp_menu_play_sound(s32);
extern s32 mp_text_entry_adopt_keyboard(void *);
extern void mp_text_entry_set_keyboard_type(void *, s32);
extern const char *text_get(s32);
extern u32 libc_strlen(const char *);
extern s32 mp_news_check_text(u8 *, u8 *, s32);
extern s32 mp_clan_create(u8 *, char *);
extern s32 mp_clan_refresh(u8 *, s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 mp_clan_answer_invite(u8 *, s32, s32, char *);
extern void mp_screen_set_hint(void *, u32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);

/* Handles the screen for a player without a clan: one button asks for a name and creates a clan,
   and the two buttons on a selected invitation confirm and accept or decline it (response 1 or
   2, probably in that order). Returns 1 when the input is consumed. */
s32 mp_clan_join_screen_update(Menu *screen, s32 input) {
    char text[0x50];
    u8 *request_object;
    u8 *clan;
    s32 id;
    s32 r;

    mp_clan_join_screen_tick_refresh((u8 *)screen);
    clan = mp_session_pal->clans;
    request_object = mp_session_pal->x68;
    if (mp_clan_join_screen_check(screen)) {
        return 1;
    }
    {
        s32 a = screen->invite_list->vtable->get_first_visible(screen->invite_list);
        s32 b = screen->invite_list->vtable->get_visible_rows(screen->invite_list);
        s32 c = screen->invite_list->vtable->get_line_count(screen->invite_list);

        mp_menu_scrollbar_place(a, b, c, screen->widget_id_base | 0xA, screen->widget_id_base | 0xB, screen->widget_id_base | 9, screen->widget_id_base | 8, screen->widget_id_base | 6);
    }
    mp_clan_join_screen_refresh_invitations(screen);
    if (mp_screen_input_selected_widget_ntsc(screen, input)) {
        return 1;
    }
    if (input == 6) {
        void *field;
        s32 saved;
        s32 result;

        mp_menu_play_sound(0x9E);
        screen->new_name[0] = 0;
        field = mp_menu_manager->x100;
        saved = mp_text_entry_adopt_keyboard(field);
        {
            Ctx *context = mp_menu_manager;
            result = mp_menu_show_text_entry((struct Context *)context, text_get(0x3113), screen->new_name, 0, 0x10, 1, 0, 0, 0);
        }
        mp_text_entry_set_keyboard_type(field, saved);
        if (result != 2 && libc_strlen(screen->new_name) != 0) {
            mp_menu_play_sound(0xA0);
            if (mp_news_check_text(request_object, (u8 *)screen->new_name, 0)) {
                if (!mp_clan_create(clan, screen->new_name)) {
                    Glob *g = mp_session_pal;
                    s32 err = g->error_code;

                    g->error_code = 0;
                    if (err == 0x18) {
                        Ctx *context = mp_menu_manager;
                        char *title = mp_clan_join_blank_title;

                        mp_menu_show_message_box(context, (s32)title, (s32)text_get(0x12DE), 4, 0, 0, 0, 0.6f);
                    } else {
                        Ctx *context = mp_menu_manager;
                        char *title = mp_clan_join_blank_title;

                        mp_menu_show_message_box(context, (s32)title, (s32)text_get(0x12DB), 4, 0, 0, 0, 0.6f);
                    }
                }
                mp_clan_refresh(clan, 0);
            } else {
                Ctx *context = mp_menu_manager;
                const char *label = text_get(0x3114);

                mp_menu_show_message_box(context, (s32)label, (s32)text_get(0x3115), 4, 0, 0, 0, 0.6f);
            }
        } else {
            mp_menu_play_sound(0x9F);
        }
        return 1;
    }
    if (input == 7) {
        if (screen->focus_slot == 3) {
            r = screen->invite_list->vtable->get_cursor(screen->invite_list);
            if (r >= 0 && (id = screen->invite_ids[r]) >= 0) {
                const char *fmt = text_get(0x149E);
                Ctx *context;

                libc_sprintf(text, fmt, screen->invite_list->vtable->get_selected_text(screen->invite_list));
                context = mp_menu_manager;
                if (mp_menu_show_message_box(context, (s32)text_get(0x1031), (s32)text, 3, 0, 0, 0, 0.6f) == 1) {
                    mp_clan_answer_invite(clan, id, 1, mp_clan_join_blank_title);
                }
                mp_clan_refresh(mp_session_pal->clans, 0);
                screen->refresh_pending = 1;
            }
            return 1;
        }
    } else if (input == 8) {
        if (screen->focus_slot == 3) {
            r = screen->invite_list->vtable->get_cursor(screen->invite_list);
            if (r >= 0 && (id = screen->invite_ids[r]) >= 0) {
                const char *fmt = text_get(0x1039);
                Ctx *context;
                s32 result;

                libc_sprintf(text, fmt, screen->invite_list->vtable->get_selected_text(screen->invite_list));
                context = mp_menu_manager;
                result = mp_menu_show_message_box(context, (s32)text_get(0x1031), (s32)text, 3, 0, 0, 0, 0.6f);
                if (result == 1) {
                    mp_clan_answer_invite(mp_session_pal->clans, id, 2, mp_clan_join_blank_title);
                    screen->refresh_pending = result;
                }
            }
            return 1;
        }
    }
    if (screen->focus_slot != -1) {
        mp_screen_set_hint(screen, screen->widgets[screen->focus_slot]->vtable->get_hint_element(screen->widgets[screen->focus_slot]));
    } else {
        mp_screen_set_hint(screen, 0xFFFFFFFF);
    }
    return 0;
}
