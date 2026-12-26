#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct ChannelRecord {
    s32 f0[6];
    s32 f18;
    s32 f1C[25];
    u8 is_last;
    u8 f81[3];
} ChannelRecord;

typedef struct Heap {
    s32 (*cmp)(ChannelRecord *, ChannelRecord *);
    s32 count;
    ChannelRecord **arr;
} Heap;

typedef struct BlockPool {
    s32 f0[3];
    s32 fC;
    s32 f10[2];
    s32 free_count;
    ChannelRecord *free_head;
} BlockPool;

typedef struct ChannelList {
    u8 pad[0x198];
    u8 f0;
    u8 f8;
    u8 f9[2];
    s32 fC;
    s32 f10;
    s32 f14[2];
    s32 visible_page;
    s32 f2C;
    Heap pages[2];
    BlockPool *record_pool;
} ChannelList;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x42];
    ChannelList *f60;
} Glob;

extern Glob *mp_session;

static inline ChannelRecord *pool_alloc(BlockPool *pool) {
    ChannelRecord *item = pool->free_head;
    if (item != 0) {
        pool->free_head = *(ChannelRecord **)((s32)item + pool->fC);
        pool->free_count--;
    }
    return item;
}

/* Reply callback for one channel: inserts it into the page being received; on the last reply it
   sorts that page, returns the old page to the pool and makes the new one visible. */
void mp_channel_receive_channel(ChannelRecord *reply) {
    ChannelList *channels;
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
    ChannelRecord *val;
    ChannelRecord *tmp;

    channels = mp_session->f60;
    if (channels->f0 == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    incoming = 0;
    if (channels->visible_page == 0) {
        incoming = 1;
    }
    page = &channels->pages[incoming];
    if (reply->f18 == 0) {
        if (page->count < channels->f2C) {
            ChannelRecord *item = pool_alloc(channels->record_pool);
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
    if (channels->visible_page >= 0) {
        old_page = &channels->pages[channels->visible_page];
    }
    if (old_page != 0) {
        for (m = 0; m < old_page->count; m++) {
            BlockPool *pool = channels->record_pool;
            ChannelRecord *item = old_page->arr[m];
            *(ChannelRecord **)((s32)item + pool->fC) = pool->free_head;
            pool->free_head = item;
            pool->free_count++;
        }
        old_page->count = 0;
    }
    channels->visible_page = incoming;
    channels->f10 = channels->fC;
    channels->f8 = 0;
}
