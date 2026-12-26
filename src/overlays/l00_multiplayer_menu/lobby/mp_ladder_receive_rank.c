/* cflags: -O2 -G8 -Wuninitialized */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/lobby/mp_ladder_receive_rank.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct MpLadderRankReply {
    s32 f0[6];
    s32 status;
    s32 f1C[110];
    u8 is_last;
    u8 f1D5[3];
} MpLadderRankReply;
typedef struct PriorityQueue {
    s32 (*compare)(MpLadderRankReply *, MpLadderRankReply *);
    s32 count;
    MpLadderRankReply **entries;
} PriorityQueue;
typedef struct MpLadderBlockPool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    MpLadderRankReply *free_list;
} MpLadderBlockPool;
typedef struct MpLadder {
    u8 enabled;
    u8 f1[3];
    s32 front_index;
    u8 pending;
    u8 f9[3];
    s32 request_time;
    s32 results_time;
    u8 unknown14[0x50];
    s32 capacity;
    PriorityQueue heaps[2];
    MpLadderBlockPool *pool;
} MpLadder;
typedef struct MpLadderLobby {
    u8 f0[0x1D];
    u8 ignore_replies;
    u8 f1E[0x32];
    MpLadder *ladder;
} MpLadderLobby;
extern void *mp_session;
extern void *libc_memset(void *, s32, unsigned int);
static inline MpLadderRankReply *pool_alloc(MpLadderBlockPool *pool) {
    MpLadderRankReply *item = pool->free_list;
    if (item != 0) {
        pool->free_list = *(MpLadderRankReply **)((unsigned char *)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}
/* Receives one ladder rank reply: inserts it into the back queue, or on the last reply sorts
   that queue, returns the old entries to the pool and swaps the queues. */
void mp_ladder_receive_rank(MpLadderRankReply *reply) {
    MpLadder *ladder;
    PriorityQueue *back;
    PriorityQueue *front;
    s32 back_index;
    s32 status;
    s32 c2;
    s32 i;
    s32 k;
    s32 m;
    s32 n;
    s32 j;
    s32 child;
    s32 parent;
    MpLadderRankReply *moved;
    MpLadderRankReply *tmp;
    ladder = ((MpLadderLobby *)mp_session)->ladder;
    if (ladder->enabled == 0) {
        return;
    }
    if (((MpLadderLobby *)mp_session)->ignore_replies != 0) {
        return;
    }
    back_index = 0;
    if (ladder->front_index == 0) {
        back_index = 1;
    }
    back = &ladder->heaps[back_index];
    status = reply->status;
    if (status == 0) {
        if (back->count < ladder->capacity) {
            MpLadderRankReply *item = pool_alloc(ladder->pool);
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
    } else if (status != 1) {
        if (reply->is_last != 0) {
            libc_memset(reply, 0, 0x1D8);
            reply->is_last = 1;
        } else {
            libc_memset(reply, 0, 0x1D8);
        }
    } else {
        reply->is_last = status;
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
                child = (s32)((u32)j * 2U + 1U);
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
                        child = (s32)((u32)j * 2U + 1U);
                    }
                } while (child < 0);
                back->entries[j] = moved;
            }
        }
    }
    front = 0;
    if (ladder->enabled != 0 && ladder->front_index >= 0) {
        front = &ladder->heaps[ladder->front_index];
    }
    if (front != 0) {
        for (m = 0; m < front->count; m++) {
            MpLadderBlockPool *pool = ladder->pool;
            MpLadderRankReply *item = front->entries[m];
            *(MpLadderRankReply **)((unsigned char *)item + pool->link_offset) = pool->free_list;
            pool->free_list = item;
            pool->free_count++;
        }
        front->count = 0;
    }
    ladder->front_index = back_index;
    ladder->results_time = ladder->request_time;
    ladder->pending = 0;
}
