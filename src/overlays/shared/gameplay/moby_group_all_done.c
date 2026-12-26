#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32 a, s32 b, s32 c);
extern s32 moby_list_short;
extern s32 moby_group_max_short;
extern u16 *moby_group_lists_short[];

/* Returns 0 when the group id is -1 or when any member's check callback (class table 0xC)
   returns zero, else 1. */
s32 moby_group_all_done(s32 group) {
    u16 *p;
    u8 *member;
    s32 *callbacks;

    if (group == -1) {
        return 0;
    }
    p = moby_group_lists_short[group];
    if ((group & 0xFF) != 0xFF) {
        if (moby_group_max_short < group) {
            return 1;
        }
        if (p == 0) {
            return 1;
        }
        do {
            member = (u8 *)moby_list_short + ((*p & 0x7FFF) << 8);
            if (member == 0) {
                break;
            }
            callbacks = (s32 *)func_L00_005DEBD0(*(s16 *)(member + 0xBC), 0xC, 0x28);
            if (callbacks != 0) {
                if (((s32 (*)(u8 *))callbacks[3])(member) == 0) {
                    return 0;
                }
            }
            p += 1;
            if ((group & 0xFF) == 0xFF) {
                break;
            }
            if (moby_group_max_short < group) {
                return 1;
            }
            if (p == 0) {
                return 1;
            }
        } while ((s16)p[-1] >= 0 || p == moby_group_lists_short[group]);
    }
    return 1;
}
