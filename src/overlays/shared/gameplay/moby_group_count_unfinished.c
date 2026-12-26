#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*fC)(void *);
} ActionCallback;

extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern u8 *moby_list_short;
extern s32 moby_group_max_short;
extern u16 *moby_group_lists_short[];

/* Counts the members of a group that have a check callback: stores that total in *total_out and
   returns how many of them answer zero. Returns -1 when the group id is -1. */
s32 moby_group_count_unfinished(s32 group, s32 *total_out) {
    s32 unfinished = -1;
    s32 pending;
    s32 total;
    u16 *p;
    u8 *member;
    ActionCallback *cb;

    if (group != -1) {
        pending = 0;
        total = 0;
        p = moby_group_lists_short[group];
        if ((group & 0xFF) != 0xFF && moby_group_max_short >= group && p != 0) {
            do {
                member = moby_list_short + ((*p & 0x7FFF) << 8);
                if (member == 0) break;
                cb = func_L00_005DEBD0(*(s16 *)(member + 0xBC), 0xC, 0x28);
                if (cb != 0) {
                    total++;
                    if (cb->fC(member) == 0) pending++;
                }
                p++;
                if ((group & 0xFF) == 0xFF) break;
                if (moby_group_max_short < group) break;
                if (p == 0) break;
            } while (*(s16 *)(p - 1) >= 0 || p == moby_group_lists_short[group]);
        }
        if (total_out != 0) *total_out = total;
        unfinished = pending;
    }
    return unfinished;
}
