#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

typedef struct Item {
    s32 f0[6];
    s32 f18;
    s32 f1C[111];
    u8 f1D8;
    u8 f1D9[3];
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
    u8 f0[0x3D0];
    u8 f3D0;
    u8 f3D1[3];
    s32 f3D4;
    u8 f3D8;
    u8 f3D9[3];
    s32 f3DC;
    s32 f3E0;
    s32 f3E4;
    Heap heaps[2];
    Pool *f400;
} Mgr;

typedef struct Glob {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x1E];
    Mgr *f3C;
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

/* Handles one reply entry of the clan member list: queues a copy in the hidden queue while the
   reply's status is 0; on the final entry it runs a heap-style reorder (its sift-down test never
   passes), recycles the shown queue's entries and makes the new queue the shown one. Other
   statuses clear the entry. */
void func_L00_007699A0(Item *entry) {
    Mgr *clan;
    Heap *incoming;
    Heap *shown;
    s32 back_index;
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

    clan = mp_session->f3C;
    if (clan->f3D0 == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    back_index = 0;
    if (clan->f3D4 == 0) {
        back_index = 1;
    }
    incoming = &clan->heaps[back_index];
    status = entry->f18;
    if (status == 0) {
        if (incoming->count < clan->f3E4) {
            Item *item = pool_alloc(clan->f400);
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
        if (entry->f1D8 != 0) {
            libc_memset(entry, 0, 0x1DC);
            entry->f1D8 = 1;
        } else {
            libc_memset(entry, 0, 0x1DC);
        }
    } else {
        entry->f1D8 = status;
    }
    if (entry->f1D8 == 0) {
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
    if (clan->f3D0 != 0 && clan->f3D4 >= 0) {
        shown = &clan->heaps[clan->f3D4];
    }
    if (shown != 0) {
        for (m = 0; m < shown->count; m++) {
            Pool *pool = clan->f400;
            Item *item = shown->arr[m];
            *(Item **)((s32)item + pool->fC) = pool->f1C;
            pool->f1C = item;
            pool->f18++;
        }
        shown->count = 0;
    }
    clan->f3D4 = back_index;
    clan->f3E0 = clan->f3DC;
    clan->f3D8 = 0;
}
