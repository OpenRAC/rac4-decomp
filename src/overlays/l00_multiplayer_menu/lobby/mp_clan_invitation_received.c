#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 f0[6];
    s32 status;
    s32 f1C[62];
    u8 f114;
    u8 f115[3];
} Item;

typedef struct Heap {
    s32 (*cmp)(Item *, Item *);
    s32 count;
    Item **arr;
} Heap;

typedef struct Pool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    Item *free_head;
} Pool;

typedef struct Mgr {
    u8 pad[0x478];
    u8 is_set_up;
    u8 f1[3];
    s32 shown_queue;
    u8 is_requesting;
    u8 f9[3];
    s32 fC;
    s32 f10;
    s32 capacity;
    Heap heaps[2];
    Pool *pool;
} Mgr;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x1E];
    Mgr *clan;
} Glob;

extern Glob *mp_session;
extern s32 libc_memset(void *, s32, s32);

static inline Item *pool_alloc(Pool *pool) {
    Item *item = pool->free_head;
    if (item != 0) {
        pool->free_head = *(Item **)((s32)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}

/* Handles one reply entry of the incoming invitation list: queues a copy in the hidden queue
   while the reply's status is 0; on the final entry it runs a heap-style reorder (its sift-down
   test never passes), recycles the shown queue's entries and makes the new queue the shown one.
   Other statuses clear the entry. */
void mp_clan_invitation_received(Item *entry) {
    Mgr *clan;
    Heap *incoming;
    Heap *shown;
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
    Item *val;
    Item *tmp;

    clan = mp_session->clan;
    if (clan->is_set_up == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    back_index = 0;
    if (clan->shown_queue == 0) {
        back_index = 1;
    }
    incoming = &clan->heaps[back_index];
    status = entry->status;
    if (status == 0) {
        if (incoming->count < clan->capacity) {
            Item *item = pool_alloc(clan->pool);
            if (item != 0) {
                *item = *entry;
                i = incoming->count;
                incoming->count = i + 1;
                incoming->arr[i] = item;
                if (incoming->cmp != 0) {
                    parent = i / 2;
                    while (i > 0 && (u8)incoming->cmp(incoming->arr[parent], incoming->arr[i])) {
                        tmp = incoming->arr[parent];
                        incoming->arr[parent] = incoming->arr[i];
                        incoming->arr[i] = tmp;
                        i = parent;
                    }
                }
            }
        }
    } else if (status != 1) {
        if (entry->f114 != 0) {
            libc_memset(entry, 0, 0x118);
            entry->f114 = 1;
        } else {
            libc_memset(entry, 0, 0x118);
        }
    } else {
        entry->f114 = status;
    }
    if (entry->f114 == 0) {
        return;
    }
    if (incoming->cmp != 0 && incoming->count >= 2) {
        for (k = incoming->count - 1; k > 0; k--) {
            tmp = incoming->arr[k];
            incoming->arr[k] = incoming->arr[0];
            incoming->arr[0] = tmp;
            if (incoming->cmp != 0) {
                j = k;
                val = incoming->arr[k];
                child = j * 2 + 1;
                if (child < 0) do {
                    c2 = child + 1;
                    if (c2 < 0) {
                        if ((u8)incoming->cmp(incoming->arr[child], incoming->arr[c2])) {
                            child = c2;
                        }
                        if (incoming->cmp(val, incoming->arr[child]) == 0) {
                            break;
                        }
                        incoming->arr[j] = incoming->arr[child];
                        j = child;
                        child = j * 2 + 1;
                    }
                } while (child < 0);
                incoming->arr[j] = val;
            }
        }
    }
    shown = 0;
    if (clan->is_set_up != 0 && clan->shown_queue >= 0) {
        shown = &clan->heaps[clan->shown_queue];
    }
    if (shown != 0) {
        for (m = 0; m < shown->count; m++) {
            Pool *pool = clan->pool;
            Item *item = shown->arr[m];
            *(Item **)((s32)item + pool->link_offset) = pool->free_head;
            pool->free_head = item;
            pool->free_count++;
        }
        shown->count = 0;
    }
    clan->shown_queue = back_index;
    clan->f10 = clan->fC;
    clan->is_requesting = 0;
}
