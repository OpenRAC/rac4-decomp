#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *libc_memset(void *, s32, u32);
extern s32 block_pool_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 compare;
    s32 count;
    void *entries;
} PriorityQueue;

typedef struct {
    char f0[12];
    char fC[8];
    char f14[4];
    s32 refresh_interval;
    s32 front_index;
    char f20[4];
    s32 request_time;
    s32 results_time;
    s32 capacity;
    PriorityQueue first_queue;
    PriorityQueue second_queue;
    s32 pool;
    u32 *entry_pointers;
} MpGameList;

static inline u32 align_address(u32 address, u32 alignment)
{
    u32 remainder = address % alignment;
    if (remainder != 0) {
        address += alignment - remainder;
    }
    return address;
}

/* Lays out the game list in the buffer at the object: a block pool of 0x1A4-byte entries and two
   priority queues of the given capacity. Returns the object. */
MpGameList *mp_game_list_initialize(MpGameList *list, s32 unused, s32 capacity)
{
    u32 base;
    u32 length;
    u32 alignment = 4;
    PriorityQueue *front;
    PriorityQueue *back;

    list->refresh_interval = 10000;
    list->f0[0] = 0;
    list->fC[0] = 0;
    list->f14[0] = 0;
    list->front_index = -1;
    list->f20[0] = 0;
    list->request_time = -1;
    list->results_time = -1;
    list->capacity = capacity;

    base = align_address((u32)(list + 1), alignment);
    length = block_pool_bytes_needed(base, capacity * 2, 0x1A4, 4);
    list->pool = block_pool_create(base, length, 0x1A4, 4);
    base += length;
    base = align_address(base, alignment);
    list->entry_pointers = (u32 *)base;
    libc_memset((u32 *)base, 0, list->capacity * 8);

    front = &list->first_queue;
    back = &list->second_queue;
    front->compare = 0;
    front->entries = list->entry_pointers;
    front->count = 0;
    back->compare = 0;
    back->entries = (u32 *)((list->capacity * sizeof(u32)) + (u32)list->entry_pointers);
    back->count = 0;
    return list;
}
