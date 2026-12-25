#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E6058(void *, s32, s32);
extern void message_request_if_not_shown(s32, s32, s32);
extern s32 D_0021DA70;
extern u8 D_1F76C8[];
extern u8 *D_363038[];

// Walks the entries of D_363038; for each live one that func_L00_005E6058 accepts, calls `message_request_if_not_shown` when the time window at D_1F76C8 is clear.
void func_L05_003CA490(void *moby) {
    s32 *link = *(s32 **)((u8 *)moby + 0xAC);

    if (link != NULL && *link != -1) {
        s32 i;
        u8 **slot = D_363038;
        u8 *player = *slot;
        for (i = 0; i < 10; i++) {
            if (player != NULL && func_L00_005E6058(player + 0xA0, *link, 0) != 0) {
                u8 *w = D_1F76C8;
                if (*(u16 *)(w + 0x24) == 0 || (u32)(D_0021DA70 - *(s32 *)(w + 0x28)) > 0x34BC0U) {
                    message_request_if_not_shown(0x2F9C, 0x672, 2);
                }
            }
            slot++;
            player = *slot;
        }
    }
}
