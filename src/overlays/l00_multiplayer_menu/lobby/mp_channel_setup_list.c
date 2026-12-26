/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/lobby/mp_channel_setup_list.c, with the US names. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CD5F0 (src/levels/39_multiplayer_menu/L39_006CCE90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(s32, s32, s32, s32);
typedef struct {
    s32 compare;
    s32 count;
    u32 entries;
} MpChannelPage;
typedef struct {
    u8 padding_0[0x198];
    u8 list_enabled;
    u8 list_pending;
    u8 padding_19A[0x16];
    s32 list_capacity;
    MpChannelPage visible_page;
    MpChannelPage incoming_page;
    s32 pool;
    u32 entries;
} MpChannelList;
extern s32 block_pool_bytes_needed(s32, s32, s32, s32);
extern s32 block_pool_create(s32, s32, s32, s32);
extern void libc_memset(void *, s32, s32);
/* Sets up the channel list storage once: a record pool and two pointer arrays, one for the
   visible page and one for the page being received. */
void mp_channel_setup_list(MpChannelList *channels, u32 base, s32 unused, s32 capacity) {
    u32 cursor;
    u32 pool_bytes;
    u32 align;
    MpChannelPage *visible;
    MpChannelPage *incoming;
    if (channels->list_enabled == 0) {
        channels->list_pending = 0;
        channels->list_capacity = capacity;
        channels->list_enabled = 1;
        cursor = base;
        pool_bytes = block_pool_bytes_needed(base, capacity * 2, 132, 4);
        channels->pool = block_pool_create(cursor, pool_bytes, 132, 4);
        cursor += pool_bytes;
        align = 4;
        cursor = (cursor % align) ? cursor + (align - cursor % align) : cursor;
        channels->entries = cursor;
        libc_memset((void *)cursor, 0, channels->list_capacity * 8);
        visible = &channels->visible_page;
        incoming = &channels->incoming_page;
        visible->compare = 0;
        visible->entries = channels->entries;
        visible->count = 0;
        incoming->compare = 0;
        incoming->entries = channels->list_capacity * 4 + channels->entries;
        incoming->count = 0;
    }
}
