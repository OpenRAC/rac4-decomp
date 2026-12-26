#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct MemoryLayout {
    char pad[0x18];
    s32 pool_base, pool_entries;
} MemoryLayout;
extern MemoryLayout memory_layout[];
extern s32 joint_pool_entries;
extern s32 joint_pool_base;
extern void joint_pool_reset(void);
extern void anim_cache_init(void);

/* Copy the pending state fields and initialize both state groups. */
void joint_pool_init(void)
{
    joint_pool_base = memory_layout[0].pool_base;
    joint_pool_entries = memory_layout[0].pool_entries;
    joint_pool_reset();
    anim_cache_init();
}
