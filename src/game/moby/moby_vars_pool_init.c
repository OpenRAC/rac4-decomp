#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *moby_vars_pool_data_base;
extern u8 *moby_vars_run_table;
extern u8 *moby_vars_first_vacant_record;
extern s32 D_00221424;
extern s32 D_00221428;
extern void fill_words(void *, s32, s32);

/* Sets up a block of count words at base: end pointer, start and current pointers, two
 * counters cleared, the block zeroed, and returns the end rounded up to 64 bytes. */
u32 moby_vars_pool_init(s32 count, u8 *base)
{
    u8 *p = base;
    s32 size = count * 4;
    moby_vars_pool_data_base = p + size;
    moby_vars_run_table = p;
    moby_vars_first_vacant_record = p;
    D_00221424 = 0;
    D_00221428 = 0;
    fill_words(p, 0, size);
    return ((u32)(base = moby_vars_pool_data_base) + 0x3F) & ~0x3F;
}
