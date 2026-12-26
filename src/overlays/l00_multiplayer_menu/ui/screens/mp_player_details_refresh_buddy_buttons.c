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
    u8 p8[8];
    s32 revision;
    u8 p14[0x14];
    PlayerListPage pages[1];
} PlayerListPages;

typedef struct BuddyButtonsSession {
    u8 p0[0x34];
    s32 *account;
    PlayerListPages *buddy_list;
} BuddyButtonsSession;

typedef struct PlayerDetailsButtons {
    u8 p0[0xFC];
    ButtonWidget *add_buddy_button;
    ButtonWidget *remove_buddy_button;
    ButtonWidget *add_ignore_button;
    u8 p108[0x158];
    s32 account_id;
    u8 p264[0x1B];
    u8 is_buddy;
    s32 buddy_revision;
    u8 is_ignored;
} PlayerDetailsButtons;

/* When the buddy list revision changes, looks up whether the shown account is a buddy and sets
   the add and remove buddy buttons to match; for the local player both are turned off. */
void mp_player_details_refresh_buddy_buttons(PlayerDetailsButtons *screen) {
    BuddyButtonsSession *g = (BuddyButtonsSession *)mp_session;
    PlayerListPages *buddies = g->buddy_list;
    s32 revision;
    s32 account_id;
    s32 n;
    s32 i;
    s32 m;
    PlayerListPage *list;
    u8 found;
    ButtonWidget *ctl;

    revision = buddies->revision;
    if (revision == screen->buddy_revision) {
        return;
    }
    screen->buddy_revision = revision;
    account_id = screen->account_id;
    if (*g->account == account_id) {
        ctl = screen->add_buddy_button;
        ctl->vt->set_state4(ctl, 3, 0);
        ctl = screen->remove_buddy_button;
        ctl->vt->set_state4(ctl, 0, 0);
        return;
    }
    found = 0;
    list = 0;
    if (buddies->enabled != 0) {
        n = buddies->front_index;
        if (n >= 0) {
            list = &buddies->pages[n];
        }
    }
    if (list != 0) {
        for (i = 0; i < list->count; i++) {
            if (list->entries[i]->account_id == account_id) {
                found = 1;
                break;
            }
        }
    }
    screen->is_buddy = found;
    if (screen->is_buddy != 0) {
        ctl = screen->add_buddy_button;
        ctl->vt->set_state4(ctl, 0, 0);
        ctl = screen->remove_buddy_button;
        ctl->vt->set_state4(ctl, 4, 0);
    } else {
        ctl = screen->add_buddy_button;
        m = 4;
        if (screen->is_ignored != 0) {
            m = 3;
        }
        ctl->vt->set_state4(ctl, m, 0);
        ctl = screen->remove_buddy_button;
        ctl->vt->set_state4(ctl, 0, 0);
    }
    if (screen->is_ignored == 0) {
        ctl = screen->add_ignore_button;
        m = 4;
        if (screen->is_buddy != 0) {
            m = 3;
        }
        ctl->vt->set_state4(ctl, m, 0);
    }
}
