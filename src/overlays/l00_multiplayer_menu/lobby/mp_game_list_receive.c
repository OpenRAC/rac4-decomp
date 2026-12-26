#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpGameListReply {
    s32 f0[6];
    s32 status;
    s32 f1C[97];
    u8 is_last;
    u8 f1A1[3];
} MpGameListReply;

typedef struct PriorityQueue {
    s32 (*compare)(MpGameListReply *, MpGameListReply *);
    s32 count;
    MpGameListReply **entries;
} PriorityQueue;

typedef struct MpBlockPool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    MpGameListReply *free_list;
} MpBlockPool;

typedef struct MpGameListReceive {
    s32 f0[7];
    s32 front_index;
    u8 pending;
    u8 f21[3];
    s32 request_time;
    s32 results_time;
    s32 capacity;
    PriorityQueue heaps[2];
    MpBlockPool *pool;
} MpGameListReceive;

typedef struct MpGameListLobby {
    u8 f0[0x1D];
    u8 ignore_replies;
    u8 f1E[0x26];
    MpGameListReceive *game_list;
} MpGameListLobby;

extern MpGameListLobby *mp_session;
extern PriorityQueue *mp_game_list_front_queue(MpGameListReceive *);

static inline MpGameListReply *pool_alloc(MpBlockPool *pool) {
    MpGameListReply *item = pool->free_list;
    if (item != 0) {
        pool->free_list = *(MpGameListReply **)((s32)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}

/* Receives one game list entry: inserts it into the back queue, and on the last entry sorts that
   queue, returns the old queue's entries to the pool and swaps the two. */
void mp_game_list_receive(MpGameListReply *reply) {
    MpGameListReceive *list;
    PriorityQueue *back;
    PriorityQueue *front;
    s32 back_index;
    s32 c2;
    s32 i;
    s32 k;
    s32 m;
    s32 j;
    s32 child;
    s32 parent;
    MpGameListReply *moved;
    MpGameListReply *tmp;

    list = mp_session->game_list;
    if (list == 0) {
        return;
    }
    if (mp_session->ignore_replies != 0) {
        return;
    }
    back_index = 0;
    if (list->front_index == 0) {
        back_index = 1;
    }
    back = &list->heaps[back_index];
    if (reply->status == 0) {
        if (back->count < list->capacity) {
            MpGameListReply *item = pool_alloc(list->pool);
            if (item != 0) {
                *item = *reply;
                i = back->count;
                back->count = i + 1;
                back->entries[i] = item;
                if (back->compare != 0) {
                    parent = i / 2;
                    while (i > 0 && (u8)back->compare(back->entries[parent], back->entries[i])) {
                        tmp = back->entries[parent];
                        back->entries[parent] = back->entries[i];
                        back->entries[i] = tmp;
                        i = parent;
                    }
                }
            }
        }
    }
    if (reply->is_last == 0) {
        return;
    }
    if (back->compare != 0 && back->count >= 2) {
        for (k = back->count - 1; k > 0; k--) {
            tmp = back->entries[k];
            back->entries[k] = back->entries[0];
            back->entries[0] = tmp;
            if (back->compare != 0) {
                j = k;
                moved = back->entries[k];
                child = j * 2 + 1;
                if (child < 0) do {
                    c2 = child + 1;
                    if (c2 < 0) {
                        if ((u8)back->compare(back->entries[child], back->entries[c2])) {
                            child = c2;
                        }
                        if (back->compare(moved, back->entries[child]) == 0) {
                            break;
                        }
                        back->entries[j] = back->entries[child];
                        j = child;
                        child = j * 2 + 1;
                    }
                } while (child < 0);
                back->entries[j] = moved;
            }
        }
    }
    front = mp_game_list_front_queue(list);
    if (front != 0) {
        for (m = 0; m < front->count; m++) {
            MpBlockPool *pool = list->pool;
            MpGameListReply *item = front->entries[m];
            *(MpGameListReply **)((s32)item + pool->link_offset) = pool->free_list;
            pool->free_list = item;
            pool->free_count++;
        }
        front->count = 0;
    }
    list->front_index = back_index;
    list->results_time = list->request_time;
    list->pending = 0;
}
