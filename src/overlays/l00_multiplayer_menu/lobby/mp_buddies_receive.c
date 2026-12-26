#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct BuddyRecord {
    s32 f0[6];
    s32 f18;
    s32 f1C[44];
    u8 is_last;
    u8 fCD[3];
} BuddyRecord;

typedef struct Heap {
    s32 (*cmp)(BuddyRecord *, BuddyRecord *);
    s32 count;
    BuddyRecord **arr;
} Heap;

typedef struct BlockPool {
    s32 f0[3];
    s32 fC;
    s32 f10[2];
    s32 free_count;
    BuddyRecord *free_head;
} BlockPool;

typedef struct BuddyList {
    u8 f0;
    u8 f1[3];
    s32 visible_page;
    u8 f8;
    u8 f9[3];
    s32 fC;
    s32 f10;
    s32 f14[4];
    s32 f24;
    Heap pages[2];
    BlockPool *record_pool;
} BuddyList;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x1A];
    BuddyList *f38;
} Glob;

extern Glob *mp_session;
extern s32 libc_memset(void *, s32, s32);

static inline BuddyRecord *pool_alloc(BlockPool *pool) {
    BuddyRecord *item = pool->free_head;
    if (item != 0) {
        pool->free_head = *(BuddyRecord **)((s32)item + pool->fC);
        pool->free_count--;
    }
    return item;
}

/* Buddy list reply: inserts the record into the spare page as a sorted heap, and when the
   end-of-list byte is set, sorts it, frees the old page's records and swaps the pages. */
void mp_buddies_receive(BuddyRecord *reply) {
    BuddyList *buddies;
    Heap *incoming;
    Heap *previous;
    s32 next_page;
    s32 status;
    s32 c2;
    s32 i;
    s32 k;
    s32 m;
    s32 j;
    s32 child;
    s32 parent;
    BuddyRecord *val;
    BuddyRecord *tmp;

    buddies = mp_session->f38;
    if (buddies->f0 == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    next_page = 0;
    if (buddies->visible_page == 0) {
        next_page = 1;
    }
    incoming = &buddies->pages[next_page];
    status = reply->f18;
    if (status == 0) {
        if (incoming->count < buddies->f24) {
            BuddyRecord *item = pool_alloc(buddies->record_pool);
            if (item != 0) {
                *item = *reply;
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
        if (reply->is_last != 0) {
            libc_memset(reply, 0, 0xD0);
            reply->is_last = 1;
        } else {
            libc_memset(reply, 0, 0xD0);
        }
    } else {
        reply->is_last = status;
    }
    if (reply->is_last == 0) {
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
    previous = 0;
    if (buddies->f0 != 0 && buddies->visible_page >= 0) {
        previous = &buddies->pages[buddies->visible_page];
    }
    if (previous != 0) {
        for (m = 0; m < previous->count; m++) {
            BlockPool *pool = buddies->record_pool;
            BuddyRecord *item = previous->arr[m];
            *(BuddyRecord **)((s32)item + pool->fC) = pool->free_head;
            pool->free_head = item;
            pool->free_count++;
        }
        previous->count = 0;
    }
    buddies->visible_page = next_page;
    buddies->f10 = buddies->fC;
    buddies->f8 = 0;
}
