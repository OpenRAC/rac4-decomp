#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct Obj Obj;
typedef struct VT {
    u8 pad0[0x20];
    void (*f20)(Obj *, s32, s32);
    void (*f24)(Obj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*f48)(Obj *, f32, f32);
    u8 pad4C[0x80 - 0x4C];
    void (*f80)(Obj *, s32, char **);
    u8 pad84[0x94 - 0x84];
    s32 (*f94)(Obj *);
    u8 pad98[0xA4 - 0x98];
    void (*fA4)(Obj *, s32);
    s32 (*fA8)(Obj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*f120)(Obj *);
} VT;
struct Obj {
    u8 pad0[0x58];
    VT *vt;
};

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    u8 pad1C_[0];
    char name[1];
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Net {
    u8 pad0[0x440];
    u8 x440;
    u8 pad441[3];
    s32 x444;
    u8 x448;
    u8 pad449[7];
    s32 x450;
    u8 pad454[4];
    Grp grp[1];
} Net;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *x3C;
} Ctx;

typedef struct Self {
    u8 pad0[0xC0];
    Obj *xC0;
    Obj *xC4;
    u8 padC8[0x240 - 0xC8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 request_pending;
    u8 pad261[3];
    s32 shown_revision;
    s32 sent_count;
    s32 invited_ids[64];
} Self;

typedef struct Line {
    u8 b[0x50];
} Line;

extern Line D_003C4DB0[];
extern u8 D_00171D38[];

extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void text_copy_truncated(char *, Line *, s32, f32, f32, f32);
extern void func_L00_0076A658(Net *);
extern void mp_screen_set_selection(Self *, s32, s32);

/* Requests the sent invitations when flagged and, when their revision changes, rebuilds that
   list keeping the selection. An empty list is disabled and the focus moves to the player list. */
void func_L00_00726B18(Self *screen)
{
    char *buf[64];
    Net *clan;
    Grp *invites;
    Item *e;
    s32 sel;
    s32 idx;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 t;
    f32 f;
    u8 *p;

    clan = ((Ctx *)mp_session)->x3C;
    invites = NULL;
    if (clan->x440 != 0 && clan->x444 >= 0) {
        invites = &clan->grp[clan->x444];
    }
    if (screen->request_pending != 0 && clan->x448 == 0) {
        screen->shown_revision = clan->x450;
        func_L00_0076A658(clan);
        screen->request_pending = 0;
    }
    if (invites != NULL && clan->x450 != screen->shown_revision) {
        screen->shown_revision = clan->x450;
        n = 0x40;
        v = invites->x4;
        t = v < 0x41;
        if (t != 0) {
            n = v;
        }
        screen->sent_count = n;
        sel = -1;
        idx = screen->xC0->vt->fA8(screen->xC0);
        if (idx != -1) {
            sel = screen->invited_ids[idx];
        }
        for (j = 0; j < screen->sent_count; j++) {
            e = invites->x8[j];
            buf[j] = e->name;
            screen->invited_ids[j] = e->x1C;
            if (sel == e->x1C) {
                idx = j;
            }
        }
        for (i = 0; i < screen->sent_count; i++) {
            text_from_utf8_n_mp((s32)&D_003C4DB0[i], (s32)buf[i], libc_strlen(buf[i]));
            f = screen->xC0->vt->f120(screen->xC0);
            text_copy_truncated(buf[i], &D_003C4DB0[i], 0, f, func_L00_0069C148(screen->x240 | 0x26), 1.0f);
        }
        screen->xC0->vt->f80(screen->xC0, screen->sent_count, buf);
        screen->xC0->vt->fA4(screen->xC0, idx);
        p = D_00171D38;
        if (p[0xBD] == 4) {
            screen->xC0->vt->f48(screen->xC0, 1.0f, 1.0f);
        }
    }
    if (screen->sent_count <= 0) {
        screen->xC0->vt->f20(screen->xC0, 3, 0);
        if (screen->xC4->vt->f94(screen->xC4) > 0) {
            screen->xC4->vt->f24(screen->xC4, 4, 0);
            mp_screen_set_selection(screen, 5, 0);
        }
    } else {
        screen->xC0->vt->f20(screen->xC0, 4, 0);
    }
}
