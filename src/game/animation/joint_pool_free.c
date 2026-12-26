#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Binary-searches the sorted table for arg0's key, marks that entry used and bumps the table counters */
extern s32 joint_pool_base_short;
extern u8 *joint_pool_entries_short;
extern s32 D_221460;
extern s32 joint_pool_entry_count_short;
extern s32 D_221468;
extern s32 D_22146C;

/* Marks a moby's block in the joint pool as freed, to be reclaimed by the next compaction. */
void joint_pool_free(u8 *moby)
{
    s32 temp_v1;
    u8 *p;
    s32 low;
    s32 high;
    s32 mid;
    s32 key;
    s32 v;
    u8 *entry;

    temp_v1 = *(s32 *)(moby + 0x58);
    if (temp_v1 != 0) {
        p = *(u8 **)(moby + 0x24);
        if (p != 0 && p[8] != 0) {
            low = 0;
            high = joint_pool_entry_count_short;
            key = (temp_v1 - joint_pool_base_short) >> 6;
            mid = high >> 1;
            for (;;) {
                entry = (u8 *)(mid * 8 + (u32)joint_pool_entries_short);
                v = *(u16 *)(entry + 4);
                if (key < v) {
                    high = mid - 1;
                } else if (v < key) {
                    low = mid + 1;
                } else {
                    break;
                }
                mid = (high + low) >> 1;
            }
            entry[7] = 1;
            D_221468 += 1;
            D_221460 += (*(u8 **)(moby + 0x24))[8];
            if (mid < D_22146C) {
                D_22146C = mid;
            }
        }
    }
}
