#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Type1 {
    char pad[0x18];
    s32 f18, f1C;
} Type1;
extern Type1 D_0023AB00[];
extern s32 joint_pool_entries;
extern s32 joint_pool_base;
extern void joint_pool_reset(void);
extern void anim_cache_init(void);

/* Copy the pending state fields and initialize both state groups. */
void func_0046F6F8(void)
{
    joint_pool_base = D_0023AB00[0].f18;
    joint_pool_entries = D_0023AB00[0].f1C;
    joint_pool_reset();
    anim_cache_init();
}
