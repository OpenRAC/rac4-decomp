#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DA1C0 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

s32 block_pool_bytes_needed(void *, s32, s32, s32);
typedef struct {
    s32 compare;
    s32 count;
    s32 entries;
} PriorityQueue;
typedef struct {
    u8 pad0[0x15C];
    u8 f15C;
    u8 f15D;
    u8 pad15E[0x16];
    s32 capacity;
    PriorityQueue f178;
    PriorityQueue f184;
    s32 player_pool;
    s32 f194;
} ChannelPlayerList;
s32 block_pool_create(s32, s32, s32, s32);
void libc_memset(s32, s32, s32);
/* On first use lays out the channel's player pool and two queues in the given buffer for the
   given capacity. */
void mp_channel_setup_players(ChannelPlayerList *channel, s32 buffer, s32 arg2, s32 capacity) {
    u32 r;
    s32 n;
    PriorityQueue *q;
    PriorityQueue *q2;
    if (channel->f15C == 0) {
        channel->f15D = 0;
        channel->capacity = capacity;
        channel->f15C = 1;
        r = buffer;
        n = block_pool_bytes_needed((void *)buffer, capacity * 2, 0xD0, 4);
        channel->player_pool = block_pool_create(r, n, 0xD0, 4);
        r += n;
        {
            u32 align = 4;
            u32 t = r;
            u32 rem = r % align;
            if (rem != 0) {
                t = r + (align - rem);
            }
            r = t;
        }
        channel->f194 = r;
        libc_memset(r, 0, channel->capacity * 8);
        q = &channel->f178;
        q->compare = 0;
        q->entries = channel->f194;
        q->count = 0;
        q2 = &channel->f184;
        q2->compare = 0;
        q2->entries = channel->capacity * 4 + channel->f194;
        q2->count = 0;
    }
}
