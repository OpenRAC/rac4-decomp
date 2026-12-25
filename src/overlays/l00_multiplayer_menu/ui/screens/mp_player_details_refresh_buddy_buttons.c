#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;

typedef struct Vt {
    u8 p0[0x24];
    void (*f24)(void *, s32, s32);
} Vt;

typedef struct Ctl {
    u8 p0[0x58];
    Vt *f58;
} Ctl;

typedef struct Ent {
    u8 p0[0x1C];
    s32 f1C;
} Ent;

typedef struct List {
    s32 f0;
    s32 f4;
    Ent **f8;
} List;

typedef struct St {
    u8 f0;
    u8 p1[3];
    s32 f4;
    u8 p8[8];
    s32 f10;
    u8 p14[0x14];
    List f28[1];
} St;

typedef struct G {
    u8 p0[0x34];
    s32 *f34;
    St *f38;
} G;

typedef struct Obj {
    u8 p0[0xFC];
    Ctl *add_buddy_button;
    Ctl *remove_buddy_button;
    Ctl *add_ignore_button;
    u8 p108[0x158];
    s32 account_id;
    u8 p264[0x1B];
    u8 is_buddy;
    s32 buddy_revision;
    u8 is_ignored;
} Obj;

/* When the buddy list revision changes, looks up whether the shown account is a buddy and sets
   the add and remove buddy buttons to match; for the local player both are turned off. */
void mp_player_details_refresh_buddy_buttons(Obj *screen) {
    G *g = (G *)mp_session;
    St *buddies = g->f38;
    s32 revision;
    s32 account_id;
    s32 n;
    s32 i;
    s32 m;
    List *list;
    u8 found;
    Ctl *ctl;

    revision = buddies->f10;
    if (revision == screen->buddy_revision) {
        return;
    }
    screen->buddy_revision = revision;
    account_id = screen->account_id;
    if (*g->f34 == account_id) {
        ctl = screen->add_buddy_button;
        ctl->f58->f24(ctl, 3, 0);
        ctl = screen->remove_buddy_button;
        ctl->f58->f24(ctl, 0, 0);
        return;
    }
    found = 0;
    list = 0;
    if (buddies->f0 != 0) {
        n = buddies->f4;
        if (n >= 0) {
            list = &buddies->f28[n];
        }
    }
    if (list != 0) {
        for (i = 0; i < list->f4; i++) {
            if (list->f8[i]->f1C == account_id) {
                found = 1;
                break;
            }
        }
    }
    screen->is_buddy = found;
    if (screen->is_buddy != 0) {
        ctl = screen->add_buddy_button;
        ctl->f58->f24(ctl, 0, 0);
        ctl = screen->remove_buddy_button;
        ctl->f58->f24(ctl, 4, 0);
    } else {
        ctl = screen->add_buddy_button;
        m = 4;
        if (screen->is_ignored != 0) {
            m = 3;
        }
        ctl->f58->f24(ctl, m, 0);
        ctl = screen->remove_buddy_button;
        ctl->f58->f24(ctl, 0, 0);
    }
    if (screen->is_ignored == 0) {
        ctl = screen->add_ignore_button;
        m = 4;
        if (screen->is_buddy != 0) {
            m = 3;
        }
        ctl->f58->f24(ctl, m, 0);
    }
}
