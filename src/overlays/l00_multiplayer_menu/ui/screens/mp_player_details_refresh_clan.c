/* C adapted from OpenRAC/rac3-decomp func_L00_006B6158. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct E {
    u8 pad0[0x1C];
    s32 f1C;
} E;

typedef struct I {
    s32 f0;
    s32 count;
    E **arr;
} I;

typedef struct M {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[4];
    I items[1];
} M;

typedef struct L {
    s32 f0;
    u8 pad4[0x3D0 - 4];
    M a;
    u8 pad3F4[0x440 - 0x3F4];
    M b;
} L;

typedef struct G {
    u8 pad0[0x3C];
    L *f3C;
} G;

typedef struct B {
    u8 v;
} B;

typedef struct T {
    u8 pad0[0x260];
    s32 account_id;
    u8 pad264[0x27E - 0x264];
    u8 clan_pending;
    u8 pad27F[0x28C - 0x27F];
    u8 request_clan;
    u8 pad28D;
    u8 is_member;
    u8 is_invited;
    s32 invitation_revision;
    s32 member_revision;
} T;

extern G *mp_session;
extern void func_L00_0076A658(L *);
extern void func_L00_007698F0(L *);

/* Requests the clan's member and sent invitation lists if asked to, and when either revision
   changes records whether the shown account is invited to or a member of the clan. */
void mp_player_details_refresh_clan(T *screen) {
    L *clan = mp_session->f3C;
    I *p;
    I *p2;
    B b;
    u8 invited;
    u8 member;
    s32 i;
    s32 id;

    if (screen->request_clan != 0) {
        if (clan->f0 >= 0 && clan->b.f8 == 0 && clan->a.f8 == 0) {
            func_L00_0076A658(clan);
            func_L00_007698F0(clan);
            screen->request_clan = 0;
        }
    }
    if (clan->b.f10 != screen->invitation_revision || clan->a.f10 != screen->member_revision) {
        b.v = 0;
        p = 0;
        if (clan->a.f0 != 0 && clan->a.f4 >= 0) {
            p = &clan->a.items[clan->a.f4];
        }
        if (p != 0) {
            if (clan->a.f8 == 0) {
                b.v = 1;
            }
        }
        if (!b.v) {
            return;
        }
        b.v = 0;
        p = 0;
        if (clan->b.f0 != 0 && clan->b.f4 >= 0) {
            p = &clan->b.items[clan->b.f4];
        }
        if (p != 0) {
            if (clan->b.f8 == 0) {
                b.v = 1;
            }
        }
        if (b.v) {
            invited = 0;
            screen->invitation_revision = clan->b.f10;
            id = screen->account_id;
            screen->member_revision = clan->a.f10;
            p = 0;
            if (clan->b.f0 != 0 && clan->b.f4 >= 0) {
                p = &clan->b.items[clan->b.f4];
            }
            if (p != 0) {
                for (i = 0; i < p->count; i++) {
                    if (p->arr[i]->f1C == id) {
                        invited = 1;
                        break;
                    }
                }
            }
            screen->is_invited = invited;
            member = 0;
            id = screen->account_id;
            p2 = 0;
            if (clan->a.f0 != 0 && clan->a.f4 >= 0) {
                p2 = &clan->a.items[clan->a.f4];
            }
            if (p2 != 0) {
                for (i = 0; i < p2->count; i++) {
                    if (p2->arr[i]->f1C == id) {
                        member = 1;
                        break;
                    }
                }
            }
            screen->is_member = member;
            screen->clan_pending = 0;
        }
    }
}
