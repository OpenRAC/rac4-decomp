/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_006DE548 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0). */

typedef struct {
    char _p0[0x1C];
    s32 f1C;
} Account;

typedef struct {
    s32 f0;
    s32 f4;
    Account **f8;
} AccountPage;

typedef struct {
    char _p0[0x3D0];
    u8 f3D0;
    char _p3D1[0x3D4 - 0x3D1];
    s32 f3D4;
    char _p3D8[0x3E8 - 0x3D8];
    AccountPage f3E8[1];
} ClanList;

typedef struct {
    u8 f0;
    char _p1[0x4 - 0x1];
    s32 f4;
    char _p8[0x28 - 0x8];
    AccountPage f28[1];
} BuddyList;

typedef struct {
    char _p0[0x34];
    s32 *f34;
    BuddyList *f38;
    ClanList *f3C;
} MultiplayerSession;

extern MultiplayerSession *mp_session[];

/* Returns how an account relates to the local player: bit 1 for a member of the first list, bit
   0 for the second, both if in both or if it is the local account without being listed. */
s32 mp_lobby_relationship(s32 account_id) {
    MultiplayerSession *g = mp_session[0];
    s32 *local_id = g->f34;
    BuddyList *buddies = g->f38;
    ClanList *clan = g->f3C;
    AccountPage *clan_page;
    AccountPage *buddy_page;
    s32 foundA;
    s32 foundB;
    s32 i;
    s8 in_clan;
    s8 in_buddies;
    s32 ret;

    foundA = 0;
    clan_page = 0;
    if (clan->f3D0 != 0 && clan->f3D4 >= 0) {
        clan_page = &clan->f3E8[clan->f3D4];
    }
    if (clan_page != 0) {
        for (i = 0; i < clan_page->f4; i++) {
            if (clan_page->f8[i]->f1C == account_id) {
                foundA = 1;
                break;
            }
        }
    }
    in_clan = foundA;
    foundB = 0;
    buddy_page = 0;
    if (buddies->f0 != 0 && buddies->f4 >= 0) {
        buddy_page = &buddies->f28[buddies->f4];
    }
    if (buddy_page != 0) {
        for (i = 0; i < buddy_page->f4; i++) {
            if (buddy_page->f8[i]->f1C == account_id) {
                foundB = 1;
                break;
            }
        }
    }
    in_buddies = foundB;
    if (in_clan && in_buddies) {
        ret = 3;
    } else if (in_clan) {
        ret = 2;
    } else if (in_buddies) {
        ret = 1;
    } else if (account_id == *local_id) {
        ret = 3;
    } else {
        ret = 0;
    }
    return ret;
}
