/* C adapted from OpenRAC/rac3-decomp func_L39_006B6158. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct ClanListEntry {
    u8 pad0[0x1C];
    s32 account_id;
} ClanListEntry;

typedef struct ClanListPage {
    s32 f0;
    s32 count;
    ClanListEntry **entries;
} ClanListPage;

typedef struct ClanList {
    u8 enabled;
    u8 pad1[3];
    s32 front_index;
    u8 pending;
    u8 pad9[7];
    s32 revision;
    u8 pad14[4];
    ClanListPage pages[1];
} ClanList;

typedef struct MpClanState {
    s32 f0;
    u8 pad4[0x3D0 - 4];
    ClanList members;
    u8 pad3F4[0x440 - 0x3F4];
    ClanList sent_invites;
} MpClanState;

typedef struct ClanCheckSession {
    u8 pad0[0x3C];
    MpClanState *clan;
} ClanCheckSession;

typedef struct B {
    u8 v;
} B;

typedef struct PlayerDetailsClanState {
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
} PlayerDetailsClanState;

extern ClanCheckSession *mp_session_pal;
extern void mp_clan_request_sent_invites_ntsc(MpClanState *);
extern void mp_clan_request_members(MpClanState *);

/* Requests the clan's member and sent invitation lists if asked to, and when either revision
   changes records whether the shown account is invited to or a member of the clan. */
void mp_player_details_refresh_clan(PlayerDetailsClanState *screen) {
    MpClanState *clan = mp_session_pal->clan;
    ClanListPage *p;
    ClanListPage *p2;
    B b;
    u8 invited;
    u8 member;
    s32 i;
    s32 id;

    if (screen->request_clan != 0) {
        if (clan->f0 >= 0 && clan->sent_invites.pending == 0 && clan->members.pending == 0) {
            mp_clan_request_sent_invites_ntsc(clan);
            mp_clan_request_members(clan);
            screen->request_clan = 0;
        }
    }
    if (clan->sent_invites.revision != screen->invitation_revision || clan->members.revision != screen->member_revision) {
        b.v = 0;
        p = 0;
        if (clan->members.enabled != 0 && clan->members.front_index >= 0) {
            p = &clan->members.pages[clan->members.front_index];
        }
        if (p != 0) {
            if (clan->members.pending == 0) {
                b.v = 1;
            }
        }
        if (!b.v) {
            return;
        }
        b.v = 0;
        p = 0;
        if (clan->sent_invites.enabled != 0 && clan->sent_invites.front_index >= 0) {
            p = &clan->sent_invites.pages[clan->sent_invites.front_index];
        }
        if (p != 0) {
            if (clan->sent_invites.pending == 0) {
                b.v = 1;
            }
        }
        if (b.v) {
            invited = 0;
            screen->invitation_revision = clan->sent_invites.revision;
            id = screen->account_id;
            screen->member_revision = clan->members.revision;
            p = 0;
            if (clan->sent_invites.enabled != 0 && clan->sent_invites.front_index >= 0) {
                p = &clan->sent_invites.pages[clan->sent_invites.front_index];
            }
            if (p != 0) {
                for (i = 0; i < p->count; i++) {
                    if (p->entries[i]->account_id == id) {
                        invited = 1;
                        break;
                    }
                }
            }
            screen->is_invited = invited;
            member = 0;
            id = screen->account_id;
            p2 = 0;
            if (clan->members.enabled != 0 && clan->members.front_index >= 0) {
                p2 = &clan->members.pages[clan->members.front_index];
            }
            if (p2 != 0) {
                for (i = 0; i < p2->count; i++) {
                    if (p2->entries[i]->account_id == id) {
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
