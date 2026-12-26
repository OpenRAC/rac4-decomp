#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    u8 _p0[0x20];
    void (*set_state)(Widget *, s32, s32);
    void (*f24)(Widget *, s32, s32);
    void (*set_text)(Widget *, s32);
    u8 _p2C[0x54 - 0x2C];
    void (*f54)(Widget *, s32);
    u8 _p58[0x60 - 0x58];
    void (*f60)(Widget *, s32, s32);
} WidgetVtbl;

struct Widget {
    u8 _p0[0x58];
    WidgetVtbl *vt;
};

typedef struct LobbyScreen {
    u8 _p0[0x18C];
    Widget *status_button;
    u8 _p190[0x260 - 0x190];
    u8 x260;
    u8 _p261[0x29C - 0x261];
    s32 shown_countdown;
} LobbyScreen;

typedef struct OnlineSessionState {
    u8 _p0[0x10];
    s32 client_index;
    u8 _p14[0x250 - 0x14];
    u8 x250;
} OnlineSessionState;

extern u8 *D_L00_0021E070;
extern s32 level_game_time_pal[];
extern OnlineSessionState online_session_state_pal;

extern s32 text_get(s32 id);
extern s32 libc_sprintf(char *, char *, ...);
extern void mp_menu_play_sound(s32 id);
extern s32 mp_lobby_menu_can_start(LobbyScreen *);

/* Updates the lobby status button: a countdown in seconds once the first slot state reaches 7,
   otherwise the host's start button or the guest's waiting text. Hides it when there is no
   roster. */
void mp_lobby_menu_update_status_button(LobbyScreen *page)
{
    u8 *roster;
    char buf[0x40];
    s32 seconds_left;
    s32 local_slot;
    s32 i;
    s32 id;

    roster = D_L00_0021E070;
    if (roster == 0) {
        goto none;
    }
    if (roster[0x10E] >= 7) {
        seconds_left = (*(s32 *)(roster + 0x1A0) - level_game_time_pal[0]) / 1000 + 1;
        libc_sprintf(buf, (char *)text_get(0x1876), seconds_left);
        if (page->shown_countdown != seconds_left) {
            mp_menu_play_sound(0x8F);
        }
        page->shown_countdown = seconds_left;
        page->status_button->vt->set_state(page->status_button, 2, 0);
        page->status_button->vt->f54(page->status_button, 0);
        page->status_button->vt->f60(page->status_button, 0x40, 1);
        page->status_button->vt->set_text(page->status_button, (s32)buf);
        return;
    }
    if (online_session_state_pal.x250 != 0) {
        if (page->x260 != 0 && mp_lobby_menu_can_start(page) != 0) {
            page->status_button->vt->f24(page->status_button, 2, 0);
            page->status_button->vt->f60(page->status_button, 0x40, 1);
        } else {
            page->status_button->vt->f24(page->status_button, 3, 0);
            page->status_button->vt->f60(page->status_button, 0x40, 0);
        }
        page->status_button->vt->set_text(page->status_button, text_get(0x2EAA));
    } else {
        local_slot = -1;
        for (i = 0; i < 10; i++) {
            if ((roster + i)[0x104] == online_session_state_pal.client_index) {
                local_slot = i;
                break;
            }
        }
        if (local_slot >= 0 && (roster + local_slot)[0x10E] == 6) {
            page->status_button->vt->set_text(page->status_button, text_get(0x16D9));
        } else {
            page->status_button->vt->set_text(page->status_button, text_get(0x1102));
        }
    }
    return;
none:
    page->status_button->vt->set_state(page->status_button, 1, 0);
}
