#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 team_play;
    s32 winning_team;
    u8 pad20[0x500 - 0x20];
    s32 slot_teams[0x6E];
    s16 f6B8[0x84];
    s32 scores[4];
} MatchResults;
extern s32 libc_strlen(u8 *);
extern u8 *match_setup;
extern MatchResults match_results_short[];

/* Sort comparison for two player slots: returns 1 when slot a belongs after slot b. Empty names
   go last, then absent slots, then players off the preferred team; the rest go by descending
   score, ties by the lower second value. */
s32 match_results_menu_sorts_after(u8 *menu, s32 a, s32 b) {
    u8 *room;
    u8 *slot_client;
    s32 team;
    s32 team_a;

    if (libc_strlen(menu + (a * 16 + 0x260)) == 0 && libc_strlen(menu + (b * 16 + 0x260)) == 0) {
        return 0;
    }
    if (libc_strlen(menu + (a * 16 + 0x260)) == 0) {
        return 1;
    }
    if (libc_strlen(menu + (b * 16 + 0x260)) == 0) {
        return 0;
    }
    room = match_setup;
    if (room != 0) {
        slot_client = room + 0x104;
        if (slot_client[a] == 0xFF) {
            return 1;
        }
        if (slot_client[b] == 0xFF) {
            return 0;
        }
    }
    if (match_results_short->team_play != 0) {
        team = match_results_short->winning_team;
        if (team != -1) {
            team_a = match_results_short->slot_teams[a];
            if (team_a != team) {
                if (match_results_short->slot_teams[b] == team) {
                    return 1;
                }
            } else if (match_results_short->slot_teams[b] != team_a) {
                return 0;
            }
        }
    }
    if (match_results_short->scores[a] < match_results_short->scores[b]) {
        return 1;
    }
    if (match_results_short->scores[a] == match_results_short->scores[b] && match_results_short->f6B8[a] > match_results_short->f6B8[b]) {
        return 1;
    }
    return 0;
}
