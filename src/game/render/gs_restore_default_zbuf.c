/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern int display_list_cursor;
extern u64 D_003D76D0[];
extern u8 D_003D7730[];
/* Queues the default depth buffer packet when the cache is inactive or its depth buffer value
   differs from the default. */
void gs_restore_default_zbuf(unsigned int cache)
{
    if (!*(u8 *)cache || *(u64 *)(cache + 72) != D_003D76D0[0]) {
        *(u32 *)display_list_cursor = 0x30000002;
        *(u32 *)(display_list_cursor + 4) = (u32)D_003D7730;
        *(u32 *)(display_list_cursor + 8) = 0;
        *(u32 *)(display_list_cursor + 12) = 0x50000002;
        display_list_cursor += 16;
    }
}
