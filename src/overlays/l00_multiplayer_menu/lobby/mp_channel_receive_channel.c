#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 f0[6];
    s32 f18;
    s32 f1C[25];
    u8 f80;
    u8 f81[3];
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
    u8 pad[0x198];
    u8 f0;
    u8 f8;
    u8 f9[2];
    s32 fC;
    s32 f10;
    s32 f14[2];
    s32 f4;
    s32 f2C;
    Heap heaps[2];
    Pool *f48;
} Mgr;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x42];
    Mgr *f60;
} Glob;

extern Glob *mp_session;

static inline Item *pool_alloc(Pool *pool) {
    Item *item = pool->f1C;
    if (item != 0) {
        pool->f1C = *(Item **)((s32)item + pool->fC);
        pool->f18--;
    }
    return item;
}

/* Reply callback for one channel: inserts it into the page being received; on the last reply it
   sorts that page, returns the old page to the pool and makes the new one visible. */
void mp_channel_receive_channel(Item *reply) {
    Mgr *channels;
    Heap *page;
    Heap *old_page;
    s32 incoming;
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

    channels = mp_session->f60;
    if (channels->f0 == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    incoming = 0;
    if (channels->f4 == 0) {
        incoming = 1;
    }
    page = &channels->heaps[incoming];
    if (reply->f18 == 0) {
        if (page->count < channels->f2C) {
            Item *item = pool_alloc(channels->f48);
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
    }
    if (reply->f80 == 0) {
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
    if (channels->f4 >= 0) {
        old_page = &channels->heaps[channels->f4];
    }
    if (old_page != 0) {
        for (m = 0; m < old_page->count; m++) {
            Pool *pool = channels->f48;
            Item *item = old_page->arr[m];
            *(Item **)((s32)item + pool->fC) = pool->f1C;
            pool->f1C = item;
            pool->f18++;
        }
        old_page->count = 0;
    }
    channels->f4 = incoming;
    channels->f10 = channels->fC;
    channels->f8 = 0;
}
