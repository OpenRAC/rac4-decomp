#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpIgnoreReply {
    s32 f0[6];
    s32 status;
    s32 account_id;
    s32 f20[9];
    u8 is_last;
    u8 f45[3];
} MpIgnoreReply;

typedef struct PriorityQueue {
    s32 (*compare)(MpIgnoreReply *, MpIgnoreReply *);
    s32 count;
    MpIgnoreReply **entries;
} PriorityQueue;

typedef struct MpIgnoreBlockPool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    MpIgnoreReply *free_list;
} MpIgnoreBlockPool;

typedef struct MpIgnoreList {
    u8 enabled;
    u8 f1[3];
    s32 front_index;
    u8 pending;
    u8 f9[3];
    s32 request_time;
    s32 results_time;
    s32 id_count;
    s32 *ids;
    s32 f1C[4];
    s32 capacity;
    PriorityQueue heaps[2];
    MpIgnoreBlockPool *pool;
} MpIgnoreList;

typedef struct MpIgnoreLobby {
    u8 f0[0x1D];
    u8 ignore_replies;
    u8 f1E[0x2E];
    MpIgnoreList *ignore_list;
} MpIgnoreLobby;

extern MpIgnoreLobby *mp_session;
extern s32 libc_memset(void *, s32, s32);

static inline MpIgnoreReply *pool_alloc(MpIgnoreBlockPool *pool) {
    MpIgnoreReply *item = pool->free_list;
    if (item != 0) {
        pool->free_list = *(MpIgnoreReply **)((s32)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}

/* Receives one ignore list reply: inserts an entry into the back queue, or on the last reply
   sorts it, copies the entry ids out and swaps the queues. */
void mp_ignore_receive(MpIgnoreReply *reply) {
    MpIgnoreList *ignore;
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
    MpIgnoreReply *moved;
    MpIgnoreReply *tmp;

    ignore = mp_session->ignore_list;
    if (ignore->enabled == 0) {
        return;
    }
    if (mp_session->ignore_replies != 0) {
        return;
    }
    back_index = 0;
    if (ignore->front_index == 0) {
        back_index = 1;
    }
    back = &ignore->heaps[back_index];
    status = reply->status;
    if (status == 0) {
        if (back->count < ignore->capacity) {
            MpIgnoreReply *item = pool_alloc(ignore->pool);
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
            libc_memset(reply, 0, 0x48);
            reply->is_last = 1;
        } else {
            libc_memset(reply, 0, 0x48);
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
    front = 0;
    if (ignore->enabled != 0 && ignore->front_index >= 0) {
        front = &ignore->heaps[ignore->front_index];
    }
    if (front != 0) {
        for (m = 0; m < front->count; m++) {
            MpIgnoreBlockPool *pool = ignore->pool;
            MpIgnoreReply *item = front->entries[m];
            *(MpIgnoreReply **)((s32)item + pool->link_offset) = pool->free_list;
            pool->free_list = item;
            pool->free_count++;
        }
        front->count = 0;
    }
    ignore->id_count = back->count;
    for (n = 0; n < ignore->id_count; n++) {
        ignore->ids[n] = back->entries[n]->account_id;
    }
    ignore->front_index = back_index;
    ignore->results_time = ignore->request_time;
    ignore->pending = 0;
}
