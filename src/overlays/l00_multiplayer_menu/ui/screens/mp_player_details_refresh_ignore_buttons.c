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
    u8 f8;
    u8 p9[7];
    s32 f10;
    u8 p14[0x1C];
    List f30[1];
} St;

typedef struct G {
    u8 p0[0x34];
    s32 *f34;
    u8 p38[0x14];
    St *f4C;
} G;

typedef struct Obj {
    u8 p0[0xF8];
    Ctl *fF8;
    Ctl *fFC;
    u8 p100[4];
    Ctl *add_ignore_button;
    Ctl *remove_ignore_button;
    u8 p10C[0x154];
    s32 account_id;
    u8 p264[0x1B];
    u8 is_buddy;
    u8 p280[4];
    u8 is_ignored;
    u8 p285[3];
    s32 ignore_revision;
} Obj;

typedef struct Ready {
    u8 active;
} Ready;

static __inline__ List *current_list(St *st) {
    List *list = 0;

    if (st->f0 != 0 && st->f4 >= 0) {
        list = &st->f30[st->f4];
    }
    return list;
}

/* When the ignore list revision changes, looks up whether the shown account is ignored and sets
   the ignore, buddy and related buttons to match. */
void mp_player_details_refresh_ignore_buttons(Obj *screen) {
    G *g = (G *)mp_session;
    St *ignores = g->f4C;
    s32 i;
    List *list;
    Ready ready;
    u8 found;
    Ctl *ctl;

    ready.active = 0;
    if (ignores->f10 != screen->ignore_revision) {
        screen->ignore_revision = ignores->f10;
        list = current_list(ignores);
        if (list != 0) {
            if (ignores->f8 == 0) {
                ready.active = 1;
            }
        }
        if (!ready.active || *g->f34 == screen->account_id) {
            ctl = screen->add_ignore_button;
            ctl->f58->f24(ctl, 3, 0);
            ctl = screen->remove_ignore_button;
            ctl->f58->f24(ctl, 0, 0);
            return;
        }
        found = 0;
        list = current_list(ignores);
        if (list != 0) {
            for (i = 0; i < list->f4; i++) {
                if (list->f8[i]->f1C == screen->account_id) {
                    found = 1;
                    break;
                }
            }
        }
        screen->is_ignored = found;
        if (screen->is_ignored != 0) {
            ctl = screen->add_ignore_button;
            ctl->f58->f24(ctl, 0, 0);
            ctl = screen->remove_ignore_button;
            ctl->f58->f24(ctl, 4, 0);
            ctl = screen->fF8;
            ctl->f58->f24(ctl, 3, 0);
        } else {
            ctl = screen->add_ignore_button;
            ctl->f58->f24(ctl, screen->is_buddy != 0 ? 3 : 4, 0);
            ctl = screen->remove_ignore_button;
            ctl->f58->f24(ctl, 0, 0);
        }
        if (screen->is_buddy == 0) {
            ctl = screen->fFC;
            ctl->f58->f24(ctl, screen->is_ignored != 0 ? 3 : 4, 0);
        }
    }
}
