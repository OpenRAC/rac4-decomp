#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *libc_strncpy(void *, const void *, u32);
extern s32 game_room_has_player(void *, s32);
extern s32 mp_session;

/* Refreshes the displayed entries when the active list changes. */
void player_picker_menu_refresh_online_friends(u8 *a0)
{
    u8 *table = *(u8 **)((u8 *)mp_session + 0x38);
    u8 *list = NULL;
    s32 index, count, i, copied;
    u8 **out;
    if (table[0] != 0) {
        index = *(s32 *)(table + 4);
        if (index >= 0)
            list = table + (index * 12 + 0x28);
    }
    if (a0[0x26C]) {
        *(s32 *)(a0 + 0x274) = 0;
    } else if (list && *(s32 *)(table + 0x10) != *(s32 *)(a0 + 0x270)) {
        *(s32 *)(a0 + 0x270) = *(s32 *)(table + 0x10);
        i = 0;
        copied = 0;
        count = *(s32 *)(list + 4);
        *(s32 *)(a0 + 0x274) = count < 65 ? count : 64;
        if (*(s32 *)(a0 + 0x274) > 0) {
            out = (u8 **)(a0 + 0x738);
            do {
                u8 *entry = (*(u8 ***)(list + 8))[i];
                if (!game_room_has_player(a0, *(s32 *)(entry + 0x1C)) && *(s32 *)(entry + 0x40)) {
                    copied++;
                    libc_strncpy(*out, entry + 0x20, 14);
                    (*out)[14] = 0;
                    *(s32 *)((u8 *)out - 0x4C0) = *(s32 *)(entry + 0x1C);
                    out++;
                }
                i++;
            } while (i < *(s32 *)(a0 + 0x274));
        }
        *(s32 *)(a0 + 0x274) = copied;
    }
}
