/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void joint_pool_compact(void);
extern s32 joint_pool_entries;
extern s32 joint_pool_base;
extern s32 joint_pool_next;
extern s32 joint_pool_free_count;
extern s32 joint_pool_entry_count;

/* Gives a moby a block in the joint pool sized by its class's joint count, compacting first when
   short, and returns its address. */
s32 joint_pool_alloc(u8 *moby)
{
    u8 joint_count = (*(u8 **)(moby + 0x24))[8];

    if (joint_pool_free_count < joint_count) {
        joint_pool_compact();
    }
    *(s32 *)(moby + 0x58) = joint_pool_next;
    joint_pool_next += joint_count << 6;
    joint_pool_free_count -= joint_count;
    *(s32 *)(joint_pool_entry_count * 8 + joint_pool_entries) = (s32)moby;
    *(s16 *)(joint_pool_entry_count * 8 + joint_pool_entries + 4) = (*(s32 *)(moby + 0x58) - joint_pool_base) >> 6;
    *(u8 *)(joint_pool_entry_count * 8 + joint_pool_entries + 6) = joint_count;
    *(u8 *)(joint_pool_entry_count * 8 + joint_pool_entries + 7) = 0;
    joint_pool_entry_count++;
    return *(s32 *)(moby + 0x58);
}
