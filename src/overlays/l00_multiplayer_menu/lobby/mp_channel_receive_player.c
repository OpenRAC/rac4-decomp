#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpChannelPlayerReply {
    s32 f0[6];
    s32 status;
    s32 f1C[44];
    u8 is_last;
    u8 fCD[3];
} MpChannelPlayerReply;

typedef struct Heap {
    s32 (*cmp)(MpChannelPlayerReply *, MpChannelPlayerReply *);
    s32 count;
    MpChannelPlayerReply **arr;
} Heap;

typedef struct MpChannelBlockPool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    MpChannelPlayerReply *free_list;
} MpChannelBlockPool;

typedef struct MpChannelPlayers {
    u8 pad[0x15C];
    u8 enabled;
    u8 pending;
    u8 f15E[2];
    s32 request_time;
    s32 results_time;
    s32 f168[2];
    s32 front_index;
    s32 capacity;
    Heap heaps[2];
    MpChannelBlockPool *pool;
} MpChannelPlayers;

typedef struct MpChannelPlayerLobby {
    u8 f0[0x1D];
    u8 ignore_replies;
    u8 f1E[0x42];
    MpChannelPlayers *channel;
} MpChannelPlayerLobby;

extern MpChannelPlayerLobby *mp_session;

static inline MpChannelPlayerReply *pool_alloc(MpChannelBlockPool *pool) {
    MpChannelPlayerReply *item = pool->free_list;
    if (item != 0) {
        pool->free_list = *(MpChannelPlayerReply **)((s32)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}

/* Reply callback for one channel player: inserts it into the heap being received; on the last
   reply it sorts that page, returns the old page to the pool and makes the new one visible. */
void mp_channel_receive_player(MpChannelPlayerReply *reply) {
    MpChannelPlayers *channels;
    Heap *page;
    Heap *old_page;
    s32 incoming;
    s32 c2;
    s32 i;
    s32 k;
    s32 m;
    s32 j;
    s32 child;
    s32 parent;
    MpChannelPlayerReply *val;
    MpChannelPlayerReply *tmp;

    channels = mp_session->channel;
    if (channels->enabled == 0) {
        return;
    }
    if (mp_session->ignore_replies != 0) {
        return;
    }
    incoming = 0;
    if (channels->front_index == 0) {
        incoming = 1;
    }
    page = &channels->heaps[incoming];
    if (reply->status == 0 && page->count < channels->capacity) {
        MpChannelPlayerReply *item = pool_alloc(channels->pool);
        if (item != 0) {
            *item = *reply;
            i = page->count;
            page->count = i + 1;
            page->arr[i] = item;
            if (page->cmp != 0) {
                parent = i / 2;
                while (i > 0 && (u8)page->cmp(page->arr[parent], page->arr[i])) {
                    tmp = page->arr[parent];
                    page->arr[parent] = page->arr[i];
                    page->arr[i] = tmp;
                    i = parent;
                }
            }
        }
    }
    if (reply->is_last == 0) {
        return;
    }
    if (page->cmp != 0 && page->count >= 2) {
        for (k = page->count - 1; k > 0; k--) {
            tmp = page->arr[k];
            page->arr[k] = page->arr[0];
            page->arr[0] = tmp;
            if (page->cmp != 0) {
                j = k;
                val = page->arr[k];
                child = j * 2 + 1;
                if (child < 0) do {
                    c2 = child + 1;
                    if (c2 < 0) {
                        if ((u8)page->cmp(page->arr[child], page->arr[c2])) {
                            child = c2;
                        }
                        if (page->cmp(val, page->arr[child]) == 0) {
                            break;
                        }
                        page->arr[j] = page->arr[child];
                        j = child;
                        child = j * 2 + 1;
                    }
                } while (child < 0);
                page->arr[j] = val;
            }
        }
    }
    old_page = 0;
    if (channels->front_index >= 0) {
        old_page = &channels->heaps[channels->front_index];
    }
    if (old_page != 0) {
        for (m = 0; m < old_page->count; m++) {
            MpChannelBlockPool *pool = channels->pool;
            MpChannelPlayerReply *item = old_page->arr[m];
            *(MpChannelPlayerReply **)((s32)item + pool->link_offset) = pool->free_list;
            pool->free_list = item;
            pool->free_count++;
        }
        old_page->count = 0;
    }
    channels->front_index = incoming;
    channels->results_time = channels->request_time;
    channels->pending = 0;
}
