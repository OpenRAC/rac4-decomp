#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;

typedef struct ButtonWidgetVtable {
    u8 p0[0x24];
    void (*set_state4)(void *, s32, s32);
} ButtonWidgetVtable;

typedef struct ButtonWidget {
    u8 p0[0x58];
    ButtonWidgetVtable *vt;
} ButtonWidget;

typedef struct ListedPlayer {
    u8 p0[0x1C];
    s32 account_id;
} ListedPlayer;

typedef struct PlayerListPage {
    s32 f0;
    s32 count;
    ListedPlayer **entries;
} PlayerListPage;

typedef struct PlayerListPages {
    u8 enabled;
    u8 p1[3];
    s32 front_index;
    u8 pending;
    u8 p9[7];
    s32 revision;
    u8 p14[0x1C];
    PlayerListPage pages[1];
} PlayerListPages;

typedef struct IgnoreButtonsSession {
    u8 p0[0x34];
    s32 *account;
    u8 p38[0x14];
    PlayerListPages *ignore_list;
} IgnoreButtonsSession;

typedef struct PlayerDetailsButtons {
    u8 p0[0xF8];
    ButtonWidget *fF8;
    ButtonWidget *fFC;
    u8 p100[4];
    ButtonWidget *add_ignore_button;
    ButtonWidget *remove_ignore_button;
    u8 p10C[0x154];
    s32 account_id;
    u8 p264[0x1B];
    u8 is_buddy;
    u8 p280[4];
    u8 is_ignored;
    u8 p285[3];
    s32 ignore_revision;
} PlayerDetailsButtons;

typedef struct Ready {
    u8 active;
} Ready;

static __inline__ PlayerListPage *current_list(PlayerListPages *st) {
    PlayerListPage *list = 0;

    if (st->enabled != 0 && st->front_index >= 0) {
        list = &st->pages[st->front_index];
    }
    return list;
}

/* When the ignore list revision changes, looks up whether the shown account is ignored and sets
   the ignore, buddy and related buttons to match. */
void mp_player_details_refresh_ignore_buttons(PlayerDetailsButtons *screen) {
    IgnoreButtonsSession *g = (IgnoreButtonsSession *)mp_session;
    PlayerListPages *ignores = g->ignore_list;
    s32 i;
    PlayerListPage *list;
    Ready ready;
    u8 found;
    ButtonWidget *ctl;

    ready.active = 0;
    if (ignores->revision != screen->ignore_revision) {
        screen->ignore_revision = ignores->revision;
        list = current_list(ignores);
        if (list != 0) {
            if (ignores->pending == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active || *g->account == screen->account_id) {
            ctl = screen->add_ignore_button;
            ctl->vt->set_state4(ctl, 3, 0);
            ctl = screen->remove_ignore_button;
            ctl->vt->set_state4(ctl, 0, 0);
            return;
        }
        found = 0;
        list = current_list(ignores);
        if (list != 0) {
            for (i = 0; i < list->count; i++) {
                if (list->entries[i]->account_id == screen->account_id) {
                    found = 1;
                    break;
                }
            }
        }
        screen->is_ignored = found;
        if (screen->is_ignored != 0) {
            ctl = screen->add_ignore_button;
            ctl->vt->set_state4(ctl, 0, 0);
            ctl = screen->remove_ignore_button;
            ctl->vt->set_state4(ctl, 4, 0);
            ctl = screen->fF8;
            ctl->vt->set_state4(ctl, 3, 0);
        } else {
            ctl = screen->add_ignore_button;
            ctl->vt->set_state4(ctl, screen->is_buddy != 0 ? 3 : 4, 0);
            ctl = screen->remove_ignore_button;
            ctl->vt->set_state4(ctl, 0, 0);
        }
        if (screen->is_buddy == 0) {
            ctl = screen->fFC;
            ctl->vt->set_state4(ctl, screen->is_ignored != 0 ? 3 : 4, 0);
        }
    }
}
