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
    s32 profile_id;
    u8 pad128[0x2BC - 0x128];
    u8 saved_login[0x3C0 - 0x2BC];
} SavedProfile;

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9[0x18 - 9];
} ListedPlayer;

extern s32 mp_session_pal;
extern void *mp_menu_manager;
typedef struct { u8 pad0[0x3E]; u8 x3E; u8 pad3F[0x1E0 - 0x3F]; } Region;
extern Region mp_profiles[];
extern char D_L00_004BF5F0[];
extern char D_L00_004BF618[];
extern ListedPlayer D_001E0CF0[];
extern char *libc_strcpy(char *, char *);
extern s32 text_get(s32 arg0);
extern s32 mp_session_connect_by_name(s32 arg0, s32 arg1);
extern s32 mp_session_join_by_name(s32 arg0, s32 arg1);
extern void mp_session_close_current(void);
extern s32 mp_profile_sign_in(s32, s32);
extern s32 mp_menu_show_message_box_pal(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void mp_web_manager_ensure(u8 *arg0);
extern void mp_web_manager_destroy();
extern s32 mp_profile_parse_saved_login(s32 unused0, u8 *arg1, s32 arg2, s32 arg3);
extern s32 mp_profile_menu_wait_for_login(void *arg0, s32 arg1);
extern s32 mp_profile_read_dnas_record();
extern s32 mp_menu_play_sound(s32);
extern s32 mp_session_disconnect(void *arg0);
extern s32 mp_session_request_list(u8 *arg0, s32 arg1, s32 arg2);

/* Loads the chosen profile: fetches the profile list, asks for confirmation when the entry has a
   saved login, and shows an error dialog on failure. On success it starts the online connection
   and moves to the next menu. */
void mp_profile_menu_load_profile(ProfileMenuScreen *page, s32 slot, s32 online) {
    char name[0x80];
    SavedProfile entries[2];
    char buf[0x100];
    u8 *card = *(u8 **)((u8 *)mp_session_pal + 0x64);
    s32 profile_id = 0;
    s32 entry_index;
    s32 result;
    s32 i;
    s32 t;
    void *ctx;

    page->xD4->vt->set_state(page->xD4, 1, 0);
    page->xDC->vt->set_state(page->xDC, 1, 0);
    page->xD8->vt->set_state(page->xD8, 1, 0);
    page->status_text->vt->set_text(page->status_text, text_get(0xF6A));
    result = mp_session_connect_by_name((s32)((&mp_profiles[slot])->x3E == 1 ? D_L00_004BF5F0 : D_L00_004BF618), 0x2760);
    if (result != 0) {
        i = mp_session_request_list(card, (s32)entries, 2);
        if (i > 0) {
            entry_index = 0;
            if (entry_index < i) {
                if (mp_profile_parse_saved_login((s32)page, entries[entry_index].saved_login, (s32)buf, 0x100) != 0) {
                    ctx = mp_menu_manager;
                    t = text_get(0x3290);
                    if (mp_menu_show_message_box_pal(ctx, t, text_get(0x3433), 3, 0, 0, 0, 0.6f) == 1) {
                        mp_web_manager_ensure(mp_menu_manager);
                        if (mp_profile_menu_wait_for_login(page, (s32)buf) != 0) {
                            result = mp_profile_read_dnas_record(page);
                        } else {
                            result = 0;
                        }
                        ((u8 *)mp_menu_manager)[0x5E] = 1;
                        mp_web_manager_destroy(mp_menu_manager);
                    } else {
                        result = 0;
                    }
                }
                libc_strcpy(name, entries[entry_index].name);
                profile_id = entries[entry_index].profile_id;
            } else {
                result = 0;
            }
        } else {
            result = 0;
        }
        if (result == 0) {
            mp_session_disconnect(*(void **)((u8 *)mp_session_pal + 0x64));
            ctx = mp_menu_manager;
            t = text_get(0x12CF);
            mp_menu_show_message_box_pal(ctx, t, text_get(0xF78), 4, 0, 0, 0, 0.6f);
        } else if (mp_session_join_by_name((s32)name, profile_id) != 0) {
            page->status_text->vt->set_text(page->status_text, text_get(0xF76));
            if (mp_profile_sign_in(slot, online) == 0) {
                page->status_text->vt->set_text(page->status_text, text_get(0xF79));
                mp_session_close_current();
            } else {
                if (*(u8 *)(*(u8 **)((u8 *)mp_session_pal + 0x34) + 0x28) == 0) {
                    mp_menu_play_sound(0x1E);
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x15;
                } else {
                    *(s32 *)((u8 *)mp_menu_manager + 0x118) = 2;
                }
                *(u8 *)(*(u8 **)((u8 *)mp_session_pal + 0x38) + 8) = 0;
                for (i = 0; i < 11; i++) {
                    D_001E0CF0[i].x0 = -1;
                    D_001E0CF0[i].x4 = 0;
                    D_001E0CF0[i].x8 = 0;
                }
            }
        }
    }
    page->xD4->vt->set_state(page->xD4, 2, 0);
    page->xDC->vt->set_state(page->xDC, 2, 0);
    page->xD8->vt->set_state(page->xD8, 2, 0);
}
