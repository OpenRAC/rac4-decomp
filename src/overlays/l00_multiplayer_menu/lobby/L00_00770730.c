#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Item {
    s32 f0[6];
    s32 status;
    s32 f1C[97];
    u8 is_last;
    u8 f1A1[3];
} Item;

typedef struct PriorityQueue {
    s32 (*compare)(Item *, Item *);
    s32 count;
    Item **entries;
} PriorityQueue;

typedef struct Pool {
    s32 f0[3];
    s32 link_offset;
    s32 f10[2];
    s32 free_count;
    Item *free_list;
} Pool;

typedef struct GameList {
    s32 f0[7];
    s32 front_index;
    u8 f20;
    u8 f21[3];
    s32 f24;
    s32 f28;
    s32 capacity;
    PriorityQueue heaps[2];
    Pool *pool;
} GameList;

typedef struct Lobby {
    u8 f0[0x1D];
    u8 f1D;
    u8 f1E[0x26];
    GameList *f44;
} Lobby;

extern Lobby *mp_session;
extern PriorityQueue *mp_game_list_front_queue(GameList *);

static inline Item *pool_alloc(Pool *pool) {
    Item *item = pool->free_list;
    if (item != 0) {
        pool->free_list = *(Item **)((s32)item + pool->link_offset);
        pool->free_count--;
    }
    return item;
}

/* Receives one game list entry: inserts it into the back queue, and on the last entry sorts that
   queue, returns the old queue's entries to the pool and swaps the two. */
void func_L00_00770730(Item *reply) {
    GameList *list;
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
    Item *moved;
    Item *tmp;

    list = mp_session->f44;
    if (list == 0) {
        return;
    }
    if (mp_session->f1D != 0) {
        return;
    }
    back_index = 0;
    if (list->front_index == 0) {
        back_index = 1;
    }
    back = &list->heaps[back_index];
    if (reply->status == 0) {
        if (back->count < list->capacity) {
            Item *item = pool_alloc(list->pool);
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
            Pool *pool = list->pool;
            Item *item = front->entries[m];
            *(Item **)((s32)item + pool->link_offset) = pool->free_list;
            pool->free_list = item;
            pool->free_count++;
        }
        front->count = 0;
    }
    list->front_index = back_index;
    list->f28 = list->f24;
    list->f20 = 0;
}
