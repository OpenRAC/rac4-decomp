#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 f0[6];
    s32 f18;
    s32 f1C[44];
    u8 fCC;
    u8 fCD[3];
} Item;

typedef struct Heap {
    s32 (*cmp)(Item *, Item *);
    s32 count;
    Item **arr;
} Heap;

typedef struct Pool {
    s32 f0[3];
    s32 fC;
    s32 f10[2];
    s32 f18;
    Item *f1C;
} Pool;

typedef struct Mgr {
    u8 f0;
    u8 f1[3];
    s32 f4;
    u8 f8;
    u8 f9[3];
    s32 fC;
    s32 f10;
    s32 f14[4];
    s32 f24;
    Heap heaps[2];
    Pool *f40;
} Mgr;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x1A];
    Mgr *f38;
} Glob;

extern Glob *mp_session;
extern s32 libc_memset(void *, s32, s32);

static inline Item *pool_alloc(Pool *pool) {
    Item *item = pool->f1C;
    if (item != 0) {
        pool->f1C = *(Item **)((s32)item + pool->fC);
        pool->f18--;
    }
    return item;
}

/* Buddy list reply: inserts the record into the spare page as a sorted heap, and when the
   end-of-list byte is set, sorts it, frees the old page's records and swaps the pages. */
void mp_buddies_receive(Item *reply) {
    Mgr *buddies;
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
    Item *val;
    Item *tmp;

    buddies = mp_session->f38;
    if (buddies->f0 == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    next_page = 0;
    if (buddies->f4 == 0) {
        next_page = 1;
    }
    incoming = &buddies->heaps[next_page];
    status = reply->f18;
    if (status == 0) {
        if (incoming->count < buddies->f24) {
            Item *item = pool_alloc(buddies->f40);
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
        if (reply->fCC != 0) {
            libc_memset(reply, 0, 0xD0);
            reply->fCC = 1;
        } else {
            libc_memset(reply, 0, 0xD0);
        }
    } else {
        reply->fCC = status;
    }
    if (reply->fCC == 0) {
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
    if (buddies->f0 != 0 && buddies->f4 >= 0) {
        previous = &buddies->heaps[buddies->f4];
    }
    if (previous != 0) {
        for (m = 0; m < previous->count; m++) {
            Pool *pool = buddies->f40;
            Item *item = previous->arr[m];
            *(Item **)((s32)item + pool->fC) = pool->f1C;
            pool->f1C = item;
            pool->f18++;
        }
        previous->count = 0;
    }
    buddies->f4 = next_page;
    buddies->f10 = buddies->fC;
    buddies->f8 = 0;
}
