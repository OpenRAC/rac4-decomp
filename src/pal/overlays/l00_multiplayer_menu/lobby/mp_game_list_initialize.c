#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct MenuSlotArray {
    s32 first;
    s32 last;
    void *slots;
} MenuSlotArray;

typedef struct MenuAllocation {
    char field_00[12];
    char field_0c[8];
    char field_14[4];
    s32 wait_limit;
    s32 field_1c;
    char field_20[4];
    s32 field_24;
    s32 field_28;
    s32 capacity;
    MenuSlotArray first;
    MenuSlotArray second;
    s32 buffer;
    u32 *slot_memory;
} MenuAllocation;

extern s32 block_pool_bytes_needed(s32 base, s32 count, s32 size, s32 alignment);
extern s32 block_pool_create(s32 base, s32 length, s32 size, s32 alignment);
extern void *libc_memset(void *destination, s32 value, u32 length);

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
MenuAllocation *mp_game_list_initialize(MenuAllocation *list, s32 unused, s32 capacity)
{
    u32 base;
    u32 length;
    u32 alignment = 4;
    MenuSlotArray *first;
    MenuSlotArray *second;

    list->wait_limit = 10000;
    list->field_00[0] = 0;
    list->field_0c[0] = 0;
    list->field_14[0] = 0;
    list->field_1c = -1;
    list->field_20[0] = 0;
    list->field_24 = -1;
    list->field_28 = -1;
    list->capacity = capacity;

    base = align_address((u32)(list + 1), alignment);
    length = block_pool_bytes_needed(base, capacity * 2, 0x1A4, 4);
    list->buffer = block_pool_create(base, length, 0x1A4, 4);
    base += length;
    base = align_address(base, alignment);
    list->slot_memory = (u32 *)base;
    libc_memset((u32 *)base, 0, list->capacity * 8);

    first = &list->first;
    second = &list->second;
    first->first = 0;
    first->slots = list->slot_memory;
    first->last = 0;
    second->first = 0;
    second->slots = (u32 *)((list->capacity * sizeof(u32)) + (u32)list->slot_memory);
    second->last = 0;
    return list;
}
