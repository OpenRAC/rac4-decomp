#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x500 - 0x20];
    s32 f500[0x6E];
    s16 f6B8[0x84];
    s32 f7C0[4];
} Type1;
extern s32 libc_strlen(u8 *);
extern u8 *match_setup;
extern Type1 D_1E0D78[];

/* Sort comparison for two player slots: returns 1 when slot a belongs after slot b. Empty names
   go last, then absent slots, then players off the preferred team; the rest go by descending
   score, ties by the lower second value. */
s32 func_L00_0073B378(u8 *menu, s32 a, s32 b) {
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
    if (D_1E0D78->f18 != 0) {
        team = D_1E0D78->f1C;
        if (team != -1) {
            team_a = D_1E0D78->f500[a];
            if (team_a != team) {
                if (D_1E0D78->f500[b] == team) {
                    return 1;
                }
            } else if (D_1E0D78->f500[b] != team_a) {
                return 0;
            }
        }
    }
    if (D_1E0D78->f7C0[a] < D_1E0D78->f7C0[b]) {
        return 1;
    }
    if (D_1E0D78->f7C0[a] == D_1E0D78->f7C0[b] && D_1E0D78->f6B8[a] > D_1E0D78->f6B8[b]) {
        return 1;
    }
    return 0;
}
