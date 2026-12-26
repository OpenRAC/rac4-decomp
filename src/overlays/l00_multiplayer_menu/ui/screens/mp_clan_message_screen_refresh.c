#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
void mp_clan_request_messages(void *);
extern void *mp_session;

/* Requests the clan messages when needed and, when their revision changes, shows the current one
   with a button label for a leader. With no messages it shows a placeholder. */
void mp_clan_message_screen_refresh(u8 *screen) {
    u8 *messages;
    u8 *clan;
    u8 *temp_a0;
    u8 *temp_a1;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s0_3;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;

    messages = 0;
    clan = *(u8 **)((u8 *)mp_session + 0x3C);
    if (*(u8 *)(clan + 0x408) != 0) {
        temp_v1 = *(s32 *)(clan + 0x40C);
        if (temp_v1 >= 0) {
            messages = clan + ((temp_v1 * 0xC) + 0x420);
        }
    }
    if (*(u8 *)(screen + 0x264) != 0 && *(u8 *)(clan + 0x410) == 0) {
        *(s32 *)(screen + 0x260) = *(s32 *)(clan + 0x418);
        mp_clan_request_messages(clan);
        *(u8 *)(screen + 0x264) = 0;
    }
    if (*(u8 *)(screen + 0x264) == 0) {
        temp_v1_2 = *(s32 *)(clan + 0x418);
        if (*(s32 *)(screen + 0x260) != temp_v1_2) {
            *(s32 *)(screen + 0x260) = temp_v1_2;
            temp_v0 = *(s32 *)(messages + 4);
            *(s32 *)(screen + 0x268) = temp_v0;
            if (temp_v0 == 0) {
                temp_s0 = *(u8 **)(*(u8 **)(screen + 0xB8) + 0x58);
                ((void (*)(void *, s32))(*(s32 *)(temp_s0 + 0xE8)))(*(void **)(screen + 0xB8), func_L00_005C9F50(0x101E));
                temp_a0 = *(u8 **)(screen + 0xB8);
                ((void (*)(void *, s32, s32))(*(s32 *)(*(u8 **)(temp_a0 + 0x58) + 0x20)))(temp_a0, 3, 0);
                *(s32 *)(screen + 0x26C) = -1;
                if (*(u8 *)(clan + 0x30) != 0) {
                    temp_s0_2 = *(u8 **)(*(u8 **)(screen + 0xC4) + 0x58);
                    ((void (*)(void *, s32))(*(s32 *)(temp_s0_2 + 0xE8)))(*(void **)(screen + 0xC4), func_L00_005C9F50(0xFD5));
                }
            } else {
                temp_a1 = *(u8 **)(*(u8 **)(messages + 8));
                if (*(u8 *)(temp_a1 + 0xC8) != 0) {
                    *(s32 *)(screen + 0x26C) = *(s32 *)(temp_a1 + 0xCC);
                    *(s32 *)(screen + 0x270) = *(s32 *)(temp_a1 + 0xD0);
                } else {
                    *(s32 *)(screen + 0x26C) = -1;
                }
                temp_a0 = *(u8 **)(screen + 0xB8);
                ((void (*)(void *, void *))(*(s32 *)(*(u8 **)(temp_a0 + 0x58) + 0xE8)))(temp_a0, temp_a1);
                temp_a0 = *(u8 **)(screen + 0xB8);
                ((void (*)(void *, s32, s32))(*(s32 *)(*(u8 **)(temp_a0 + 0x58) + 0x20)))(temp_a0, 2, 0);
                if (*(u8 *)(clan + 0x30) != 0) {
                    temp_s0_3 = *(u8 **)(*(u8 **)(screen + 0xC4) + 0x58);
                    ((void (*)(void *, s32))(*(s32 *)(temp_s0_3 + 0xE8)))(*(void **)(screen + 0xC4), func_L00_005C9F50(0xFD6));
                }
            }
        }
    }
}
