#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Vt {
    u8 pad0[0x44];
    s32 (*get_hint_element)(void *);
    u8 pad48[0x8C - 0x48];
    s32 (*get_visible_rows)(void *);
    s32 (*get_first_visible)(void *);
    s32 (*get_line_count)(void *);
    u8 pad98[0xA8 - 0x98];
    s32 (*get_cursor)(void *);
    u8 padAC[0xB4 - 0xAC];
    s32 (*get_selected_text)(void *);
} Vt;

typedef struct {
    u8 pad0[0x58];
    Vt *vt;
} Elem;

typedef struct {
    u8 pad0[0xB0];
    Elem *widgets[4];
    Elem *sent_list;
    Elem *candidate_list;
    u8 padC8[0x230 - 0xC8];
    s32 selected_widget;
    u8 pad234[0x240 - 0x234];
    s32 widget_id_base;
    u8 pad244[0x26C - 0x244];
    s32 invited_ids[0x42];
    s32 candidate_ids[1];
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Entry;

typedef struct {
    u8 pad0[0x5C];
    void *f5C;
} Glob;

extern Glob *mp_session;
extern void *mp_menu_manager;
extern char mp_clan_invite_blank_text[];

extern void libc_sprintf(char *, char *, ...);
extern s32 libc_strlen(char *);
extern char *text_get(s32);
extern void mp_clan_invite_screen_refresh_sent(void);
extern void mp_clan_invite_screen_refresh_candidates(Obj *);
extern void mp_menu_scrollbar_place(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern s32 mp_clan_invite_screen_check_forced_exit(Obj *);
extern s32 mp_clan_invite_screen_navigate(Obj *, s32);
extern s32 mp_screen_input_selected_widget(Obj *, s32);
extern s32 mp_menu_show_message_box(void *, char *, char *, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void mp_clan_invite_screen_cancel_invite(Obj *, s32);
extern s32 mp_menu_play_sound(s32);
extern Entry *mp_player_lookup_account_by_name(void *, char *);
extern void mp_clan_invite_player(Obj *, s32);
extern void mp_screen_set_hint(Obj *, u32);

/* Handles the invitation screen: in the sent list a confirmed entry is canceled, and in the
   player list the chosen player is invited, where the first row asks for a name to search.
   Returns 1 when the input is consumed. */
s32 mp_clan_invite_screen_update(Obj *screen, s32 input) {
    char name[0x10];
    char msg[0xF0];
    void *players;
    Elem *e;
    s32 a;
    s32 b;
    s32 c;
    s32 fl;
    s32 i;
    s32 id;
    s32 id5;
    char *fmt;
    Entry *p;
    s32 ok;
    char *nm;
    char *ms;
    void *w;

    players = mp_session->f5C;
    mp_clan_invite_screen_refresh_sent();
    mp_clan_invite_screen_refresh_candidates(screen);
    {
        s32 a1;
        s32 b1;
        s32 c1;
        s32 fl1;
        e = screen->candidate_list;
        a1 = e->vt->get_first_visible(e);
        e = screen->candidate_list;
        b1 = e->vt->get_visible_rows(e);
        e = screen->candidate_list;
        c1 = e->vt->get_line_count(e);
        fl1 = screen->widget_id_base;
        mp_menu_scrollbar_place(a1, b1, c1, fl1 | 0xA, fl1 | 0xB, fl1 | 0x9, fl1 | 0x8, fl1 | 0x6);
    }
    {
        s32 a2;
        s32 b2;
        s32 c2;
        s32 fl2;
        e = screen->sent_list;
        a2 = e->vt->get_first_visible(e);
        e = screen->sent_list;
        b2 = e->vt->get_visible_rows(e);
        e = screen->sent_list;
        c2 = e->vt->get_line_count(e);
        fl2 = screen->widget_id_base;
        mp_menu_scrollbar_place(a2, b2, c2, fl2 | 0x1B, fl2 | 0x1C, fl2 | 0x1A, fl2 | 0x19, fl2 | 0x17);
    }
    if (mp_clan_invite_screen_check_forced_exit(screen) != 0) {
        return 1;
    }
    if (mp_clan_invite_screen_navigate(screen, input) != 0) {
        return 1;
    }
    if (mp_screen_input_selected_widget(screen, input) != 0) {
        return 1;
    }
    if (input != 7) {
        goto tail;
    }
    {
        switch (screen->selected_widget) {
        case 4:
            e = screen->sent_list;
            i = e->vt->get_cursor(e);
            if (i >= 0) {
                id = screen->invited_ids[i];
                if (id >= 0) {
                    fmt = text_get(0x1B76);
                    e = screen->sent_list;
                    libc_sprintf(name, fmt, e->vt->get_selected_text(e));
                    if (mp_menu_show_message_box(mp_menu_manager, name, mp_clan_invite_blank_text, 3, 0, 0, 0, 0.6f) == 1) {
                        mp_clan_invite_screen_cancel_invite(screen, id);
                    }
                }
            }
            break;
        case 5:
            mp_menu_play_sound(0xAD);
            e = screen->candidate_list;
            i = e->vt->get_cursor(e);
            if (i >= 0) {
                if (i == 0) {
                    void *d = mp_menu_manager;
                    name[0] = 0;
                    if (mp_menu_show_text_entry(d, mp_clan_invite_blank_text, name, 0, 0xF, 0, 0, 0, 1) != 2) {
                        if (libc_strlen(name) != 0) {
                            nm = name;
                            p = mp_player_lookup_account_by_name(players, nm);
                            if (p != 0) {
                                id5 = p->f18;
                            }
                            ok = 0;
                            if (p != 0) {
                                ok = p->f18 >= 0;
                            }
                            if ((u8)ok) {
                                mp_clan_invite_player(screen, id5);
                            } else {
                                ms = msg;
                                libc_sprintf(ms, text_get(0x1175), nm);
                                w = mp_menu_manager;
                                mp_menu_show_message_box(w, text_get(0xFDE), ms, 4, 0, 0, 0, 0.6f);
                            }
                        }
                    }
                } else {
                    s32 k = screen->candidate_ids[i];
                    if (k >= 0) {
                        mp_clan_invite_player(screen, k);
                    }
                }
            }
            break;
        default:
            goto tail;
        }
        return 1;
    }
tail:
    i = screen->selected_widget;
    if (i != -1) {
        e = screen->widgets[i];
        mp_screen_set_hint(screen, e->vt->get_hint_element(e));
    } else {
        mp_screen_set_hint(screen, -1);
    }
    return 0;
}
