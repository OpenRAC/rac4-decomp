#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 game_room_has_player(void *arg0, s32 arg1);
extern s32 mp_clan_request_members(u8 *arg0);
extern s32 mp_session;

// Rebuilds the choice list at +0xD04 from the table of the current entry when the selection at +0x83C changes.
void player_picker_menu_refresh_clan_members(u8 *a0) {
    u8 *cur;
    u8 *tab;
    u8 *ent;
    u8 **slot;
    s32 i;
    s32 cnt;
    s32 lim;
    s32 sel;
    s32 v;

    cur = *(u8 **)((u8 *)mp_session + 0x3C);
    tab = NULL;
    if (*(u8 *)(cur + 0x3D0) != 0) {
        if (*(s32 *)(cur + 0x3D4) >= 0) {
            tab = cur + (*(s32 *)(cur + 0x3D4) * 0xC + 0x3E8);
        }
    }
    if (*(s32 *)cur == -1) {
        *(s32 *)(a0 + 0x840) = 0;
        return;
    }
    if (*(u8 *)(a0 + 0x838) != 0 && *(u8 *)(cur + 0x3D8) == 0) {
        *(s32 *)(a0 + 0x83C) = *(s32 *)(cur + 0x3E0);
        mp_clan_request_members(cur);
        *(u8 *)(a0 + 0x838) = 0;
    }
    if (tab != NULL && *(s32 *)(cur + 0x3E0) != *(s32 *)(a0 + 0x83C)) {
        *(s32 *)(a0 + 0x83C) = *(s32 *)(cur + 0x3E0);
        i = 0;
        cnt = 0;
        v = *(s32 *)(tab + 4);
        lim = v;
        if (v > 0x40) {
            lim = 0x40;
        }
        *(s32 *)(a0 + 0x840) = lim;
        sel = *(s32 *)(*(u8 **)((u8 *)mp_session + 0x34));
        if (lim > 0) {
            slot = (u8 **)(a0 + 0xD04);
            do {
                ent = ((u8 **)*(u8 **)(tab + 8))[i];
                if (game_room_has_player(a0, *(s32 *)(ent + 0x1C)) == 0 && *(s32 *)(ent + 0x1C) != sel && *(s32 *)(ent + 0x140) != 0) {
                    cnt += 1;
                    libc_strncpy(*slot, ent + 0x20, 0xE);
                    (*slot)[0xE] = 0;
                    *(s32 *)((u8 *)slot - 0x4C0) = *(s32 *)(ent + 0x1C);
                    slot += 1;
                }
                i += 1;
            } while (i < *(s32 *)(a0 + 0x840));
        }
        *(s32 *)(a0 + 0x840) = cnt;
    }
}
