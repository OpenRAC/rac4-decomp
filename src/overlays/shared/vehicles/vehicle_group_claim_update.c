#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 moby_list_short;
extern s32 moby_group_max_short;
extern s32 moby_group_lists_short[];

/* Waits until a member of the moby's first group has something in the seat field of its vehicle
   data, probably a driver. It then dismisses the other members, stores that member's moby index
   in every member of the second group and deletes itself. */
void vehicle_group_claim_update(u8 *moby) {
    u8 *vars;
    u8 *member;
    u8 *other;
    u8 *q;
    u8 *cb;
    u16 *a2;
    u16 *s1;
    u16 *t1;
    u8 *r0;

    moby[0x30] = 0xFF;
    vars = *(u8 **)(moby + 0xAC);
    for (a2 = (u16 *)moby_group_lists_short[*(s32 *)vars];
         (*(s32 *)vars & 0xFF) != 0xFF && moby_group_max_short >= *(s32 *)vars && a2 != NULL &&
         ((s16)a2[-1] >= 0 || a2 == (u16 *)moby_group_lists_short[*(s32 *)vars]);
         a2++) {
        member = (u8 *)(moby_list_short + ((*a2 & 0x7FFF) << 8));
        if (member == NULL) return;
        q = *(u8 **)(*(u8 **)(member + 0xAC) + 0x2E0);
        if (q != NULL && *(s32 *)(q + 0x2B8) != 0) {
            for (s1 = (u16 *)moby_group_lists_short[*(s32 *)vars];
                 (*(s32 *)vars & 0xFF) != 0xFF && moby_group_max_short >= *(s32 *)vars && s1 != NULL &&
                 ((s16)s1[-1] >= 0 || s1 == (u16 *)moby_group_lists_short[*(s32 *)vars]);
                 s1++) {
                other = (u8 *)(moby_list_short + ((*s1 & 0x7FFF) << 8));
                if (other == NULL) break;
                if (other != member) {
                    if (*(u8 *)(*(u8 **)(other + 0xAC) + 0x2F0) != 0) {
                        cb = (u8 *)func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0, 0x48);
                        ((void (*)(u8 *, s32))*(void **)(cb + 0x44))(other, 0);
                    }
                    *(u8 *)(*(u8 **)(other + 0xAC) + 0x8B) = 1;
                }
            }
            for (t1 = (u16 *)moby_group_lists_short[*(s32 *)(vars + 4)];
                 (*(s32 *)(vars + 4) & 0xFF) != 0xFF && moby_group_max_short >= *(s32 *)(vars + 4) && t1 != NULL &&
                 ((s16)t1[-1] >= 0 || t1 == (u16 *)moby_group_lists_short[*(s32 *)(vars + 4)]);
                 t1++) {
                r0 = (u8 *)(moby_list_short + ((*t1 & 0x7FFF) << 8));
                if (r0 == NULL) break;
                **(s32 **)(r0 + 0xAC) = (member - (u8 *)moby_list_short) >> 8;
            }
            func_L00_005DD4A0(moby);
        }
    }
}
