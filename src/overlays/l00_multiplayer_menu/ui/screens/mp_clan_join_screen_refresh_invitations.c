#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern void text_from_utf8_n_mp(void *, void *, s32);
extern s32 text_get(s32);
extern s32 mp_clan_request_invitations(u8 *);
extern u8 mp_clan_join_blank_title[];
extern u8 *mp_session;

typedef struct MpWidget MpWidget;

typedef struct {
    u8 pad00[0x20];
    void (*set_state)(MpWidget *, s32, s32);
    s32 (*notify_state)(MpWidget *, s32, s32);
    u8 pad28[0x58];
    s32 (*set_lines)(MpWidget *, s32, char **);
    u8 pad84[0x20];
    void (*set_cursor)(MpWidget *, s32);
    s32 (*get_cursor)(MpWidget *);
} MpWidgetVtable;

struct MpWidget {
    u8 pad00[0x58];
    MpWidgetVtable *vtable;
};

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    u8 pad20[8];
    char name[1];
} ClanInvite;

typedef struct {
    s32 f0;
    s32 count;
    ClanInvite **invites;
} ClanInviteList;

typedef struct {
    u8 pad00[0x478];
    u8 is_valid;
    u8 pad479[3];
    s32 list_index;
    u8 f480;
    u8 pad481[7];
    s32 revision;
    u8 pad48C[4];
    ClanInviteList lists[1];
} ClanState;

typedef struct {
    u8 pad00[0xBC];
    MpWidget *invite_list;
    u8 padC0[4];
    MpWidget *fC4;
    u8 padC8[0x19C];
    u8 refresh_pending;
    u8 pad265[3];
    s32 shown_revision;
    u8 pad26C[0x10];
    s32 invite_count;
    s32 invite_ids[0x40];
} MpClanJoinScreen;

typedef struct {
    char *s[2];
} Items;

/* Rebuilds the menu list from the current category when the selection counter changes. */
void mp_clan_join_screen_refresh_invitations(MpClanJoinScreen *arg0) {
    char *strings[0x40];
    ClanState *st = *(ClanState **)(mp_session + 0x3C);
    ClanInviteList *cat = NULL;

    if (st->is_valid && st->list_index >= 0) {
        cat = &st->lists[st->list_index];
    }
    if (arg0->refresh_pending == 1 && !st->f480) {
        arg0->shown_revision = st->revision;
        mp_clan_request_invitations((u8 *)st);
        arg0->refresh_pending = 0;
    }
    if (cat != NULL && st->revision != arg0->shown_revision) {
        s32 prev = -1;
        s32 max;
        s32 sel;
        s32 i;

        arg0->shown_revision = st->revision;
        {
            s32 v = cat->count;
            max = v < 0x41 ? v : 0x40;
        }
        arg0->invite_count = max;
        {
            s32 cur = arg0->invite_list->vtable->get_cursor(arg0->invite_list);
            if (cur != -1) {
                prev = arg0->invite_ids[cur];
            }
        }
        sel = 0;
        for (i = 0; i < arg0->invite_count; i++) {
            ClanInvite *item = cat->invites[i];
            strings[i] = item->name;
            arg0->invite_ids[i] = item->f1C;
            if (prev == item->f1C) {
                sel = i;
            }
        }
        if (arg0->invite_count > 0) {
            {
                char buf[0x40][0x50];
                s32 j;
                for (j = 0; j < arg0->invite_count;) {
                    text_from_utf8_n_mp(buf[j], strings[j], libc_strlen((u8 *)strings[j]));
                    strings[j] = buf[j];
                    j++;
                }
            }
            arg0->invite_list->vtable->set_lines(arg0->invite_list, arg0->invite_count, strings);
            arg0->invite_list->vtable->set_cursor(arg0->invite_list, sel);
            arg0->invite_list->vtable->notify_state(arg0->invite_list, 4, 0);
            arg0->fC4->vtable->set_state(arg0->fC4, 2, 0);
        } else {
            Items items;
            Items made;

            made.s[0] = (char *)mp_clan_join_blank_title;
            made.s[1] = (char *)text_get(0x101D);
            items = made;
            arg0->invite_list->vtable->set_lines(arg0->invite_list, 2, items.s);
            arg0->invite_list->vtable->notify_state(arg0->invite_list, 3, 0);
            arg0->fC4->vtable->set_state(arg0->fC4, 1, 0);
        }
    }
}
