#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MenuObj MenuObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(MenuObj *, s32, s32);
    u8 pad24[0xE8 - 0x24];
    void (*set_text)(MenuObj *, s32);
} WidgetVtbl;
struct MenuObj {
    u8 pad0[0x58];
    WidgetVtbl *vt;
};

typedef struct {
    u8 pad0[0xD0];
    MenuObj *status_text;
    MenuObj *xD4;
    MenuObj *xD8;
    MenuObj *xDC;
} ProfileMenuScreen;

typedef struct {
    u8 pad0[0xA4];
    char name[0x80];
    s32 id;
    u8 pad128[0x3C0 - 0x128];
} Entry;

typedef struct {
    u8 pad0[0x1D];
    char name[0x10];
    char detail[0x11];
    u8 region;
    u8 pad3F;
    u8 flags;
    u8 pad41[0xDC - 0x41];
    u8 xDC;
    u8 padDD[0x1E0 - 0xDD];
} Profile;

typedef struct {
    s32 player_id;
} Who;

typedef struct {
    u8 pad0[0x34];
    Who *local_player;
    u8 pad38[0x64 - 0x38];
    u8 *x64;
} Net;

extern Net *mp_session_pal;
extern u8 *mp_menu_manager;
extern s32 D_0017243C[];
extern u8 D_0021F50C;
s32 mp_profile_card_next_step = 0;
extern Profile mp_profiles[];
extern char D_004BF5F0[];
extern char D_004BF618[];
extern char *libc_strcpy(char *, char *);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 libc_strlen(char *);
extern s32 text_get(s32);
extern s32 memcard_screen_get_state_level(void);
extern s32 mp_session_connect_by_name(char *, s32);
extern s32 mp_session_join_by_name(char *, s32);
extern void mp_session_close_current(void);
extern void mp_account_sign_out(void);
extern s32 mp_account_delete_with_dialog(char *, char *, void *, s32);
extern u32 mp_account_profile_is_found(s32);
extern s32 mp_menu_show_message_box_pal(void *, s32, s32, s32, s32, s32, f32, s32);
extern s32 mp_menu_show_text_entry(u8 *, s32, char *, s32, s32, s32, s32, s32, s32);
extern void mp_menu_play_sound(s32);
extern s32 mp_account_anonymous_login(Who *);
extern s32 mp_session_request_list(u8 *, void *, s32);

#define SETTEXT(it, id) (it)->vt->set_text((it), func_0045E850(id))

/* Whether a list of count entries has one at index. */
static __inline__ s32 within(s32 index, s32 count) {
    return index < count;
}

/* Loads a saved profile into the multiplayer menu: asks which slot, fetches the online profile, saves it
 * under a name the player may type, then removes that profile from the list. The server is chosen by the profile's
 * region. ok is not read behind the second loop, but the disc has the test for that arm. */
void mp_profile_menu_fetch_online_profile(ProfileMenuScreen *menu, s32 slot, s32 ask)
{
    char name[0x80];
    Who *who = mp_session_pal->local_player;
    u8 *list = mp_session_pal->x64;
    u8 *dialog = mp_menu_manager;
    s32 done;
    s32 ok;
    s32 i;
    s32 reply;

    if (ask) {
        if (D_0017243C[0]) {
            reply = mp_menu_show_message_box_pal(dialog, text_get(0x1255), text_get(0x1925), 0x103, 0, 0, 0.6f, 0);
        } else {
            reply = mp_menu_show_message_box_pal(dialog, text_get(0x1255), text_get(0x1031), 0x103, 0, 0, 0.6f, 0);
        }
    } else {
        reply = mp_menu_show_message_box_pal(dialog, text_get(0x1255), text_get(0x1031), 0x103, 0, 0, 0.6f, 0);
    }
    done = 0;
    if (reply == 1) {
        if (D_0017243C[0]) {
            done = 1;
        } else if (ask) {
            s32 id = 0;

            SETTEXT(menu->status_text, 0xF6A);
            menu->xD4->vt->set_state(menu->xD4, 1, 0);
            menu->xDC->vt->set_state(menu->xDC, 1, 0);
            menu->xD8->vt->set_state(menu->xD8, 1, 0);
            ok = mp_session_connect_by_name((mp_profiles + slot)->region == 1 ? D_004BF5F0 : D_004BF618, 0x2760);
            if (ok) {
                {
                    Entry entry;
                    s32 count;

                    if ((count = mp_session_request_list(list, &entry, 1)) > 0 && within(0, count)) {
                        libc_strcpy(name, entry.name);
                        id = entry.id;
                    } else {
                        ok = 0;
                    }
                }
                if (ok && mp_session_join_by_name(name, id)) {
                    SETTEXT(menu->status_text, 0xF76);
                    if (!mp_account_anonymous_login(who)) {
                        mp_session_close_current();
                    } else if (ask) {
                        SETTEXT(menu->status_text, 0xF96);
                        if (mp_account_profile_is_found(slot)) {
                            s32 saved = 1;

                            if (mp_menu_show_message_box_pal(dialog, text_get(0xF62), text_get(0x1946), 0x103, 0, 0, 0.6f, 0) == 1) {
                                char title[0x10];
                                char detail[0x10];

                                libc_strncpy(title, mp_profiles[slot].name, 0x10);
                                title[0xF] = 0;
                                if (mp_profiles[slot].flags & 1) {
                                    libc_strncpy(detail, mp_profiles[slot].detail, 0xF);
                                } else {
                                    u8 entered;

                                    do {
                                        entered = 1;
                                        if (mp_menu_show_text_entry(dialog, text_get(0x1183), detail, 0, 0x10, 0, 0, 0, 1) == 2 ||
                                            libc_strlen(detail) == 0) {
                                            if (mp_menu_show_message_box_pal(dialog, 0, text_get(0x1B9E), 0x14, 0, 0, 0.6f, 0) == 0x10) {
                                                ok = 0;
                                            } else {
                                                entered = 0;
                                            }
                                        }
                                    } while (!entered);
                                }
                                if (mp_account_delete_with_dialog(title, detail, name, id)) {
                                    done = 1;
                                } else {
                                    done = mp_menu_show_message_box_pal(dialog, text_get(0x1255), text_get(0x1947), 0x103, 0, 0, 0.6f, 0) == 1;
                                }
                            } else {
                                mp_session_close_current();
                                done = mp_menu_show_message_box_pal(dialog, text_get(0x1255), text_get(0x3432), 0x103, 0, 0, 0.6f, 0) == 1 && saved;
                            }
                        } else {
                            done = 1;
                        }
                    }
                }
            }
        } else {
            done = 1;
        }
    }
    if (~who->player_id) {
        SETTEXT(menu->status_text, 0xF79);
        mp_account_sign_out();
    }
    if (done && memcard_screen_get_state_level() == 1) {
        for (i = slot; i < 5; i++) {
            *(mp_profiles + i) = *(mp_profiles + i + 1);
        }
        mp_profiles[5].xDC = 0;
        mp_menu_play_sound(0x68);
        D_0021F50C = 1;
        mp_profile_card_next_step = 6;
    }
    menu->xD4->vt->set_state(menu->xD4, 2, 0);
    menu->xDC->vt->set_state(menu->xDC, 2, 0);
    menu->xD8->vt->set_state(menu->xD8, 2, 0);
}
