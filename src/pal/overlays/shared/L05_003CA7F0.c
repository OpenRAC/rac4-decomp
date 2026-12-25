#include "pal/l05_00363038.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

extern s32 func_00472DF8(void *, s32, s32);
extern void message_request_if_not_shown(s32, s32, s32);
extern s32 D_0021DAF0;
extern u8 D_001F7750[];

// Walks the entries of `hero_list`; for each live one that func_00472DF8 accepts, calls `message_request_if_not_shown` when the time window at D_001F7750 is clear.
void func_L05_003CA7F0(void *moby) {
    s32 *link = *(s32 **)((u8 *)moby + 0xAC);

    if (link != NULL && *link != -1) {
        s32 i;
        u8 **slot = hero_list;
        u8 *player = *slot;
        for (i = 0; i < 10; i++) {
            if (player != NULL && func_00472DF8(player + 0xA0, *link, 0) != 0) {
                u8 *w = D_001F7750;
                if (*(u16 *)(w + 0x24) == 0 || (u32)(D_0021DAF0 - *(s32 *)(w + 0x28)) > 180000U) {
                    message_request_if_not_shown(0x2F9C, 0x672, 2);
                }
            }
            slot++;
            player = *slot;
        }
    }
}
