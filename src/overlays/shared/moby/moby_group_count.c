#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Count the entries of list group whose object passes the excluded_state filter and the need_health test through func_L00_005EAC30. */
extern void *func_L00_005EAC30(void *);
extern s32 moby_array_short;
extern u16 *moby_group_lists_short[];

/* Counts the members of a moby group whose state is not negative and differs from
   `excluded_state` (-1 for none), optionally only those with health left or no health block. */
s32 moby_group_count(s32 group, s32 excluded_state, s32 need_health) {
    u16 *member;
    u16 *members;
    u8 *moby;
    f32 *health;
    s32 count;

    if (group == -1 || group == 0xFF) {
        return 0;
    }
    count = 0;
    members = moby_group_lists_short[group];
    if (members == NULL) {
        return 0;
    }
    {
        f32 zero = 0.0f;
        member = members;
        for (;;) {
            moby = (u8 *)(((*member & 0x7FFF) << 8) + moby_array_short);
            if ((s8)moby[0x20] >= 0 && (excluded_state == -1 || (u8)moby[0x20] != excluded_state)) {
                if (need_health != 0) {
                    health = func_L00_005EAC30(moby);
                    if (health == NULL || zero < *health) {
                        count++;
                    }
                } else {
                    count++;
                }
            }
            if ((s16)*member < 0) {
                break;
            }
            member += 1;
        }
    }
    return count;
}
