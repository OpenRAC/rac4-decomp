/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern int display_list_cursor;
extern u64 gs_default_tex1_value[];
extern u8 gs_default_tex1_packet[];
/* Queues the default texture filter packet when the cache is inactive or its TEX1 value differs
   from the default. */
void gs_restore_default_tex1(unsigned int cache)
{
    if (!*(u8 *)cache || *(u64 *)(cache + 56) != gs_default_tex1_value[0]) {
        *(u32 *)display_list_cursor = 0x30000002;
        *(u32 *)(display_list_cursor + 4) = (u32)gs_default_tex1_packet;
        *(u32 *)(display_list_cursor + 8) = 0;
        *(u32 *)(display_list_cursor + 12) = 0x50000002;
        display_list_cursor += 16;
    }
}
