#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern s32 block_pool_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 count;
    s32 f4;
    u32 items;
} Type1;

typedef struct {
    u8 pad0[0x3D0];
    u8 is_set_up;
    u8 pad3D1[7];
    u8 f3D8;
    u8 pad3D9[0xB];
    s32 capacity;
    Type1 first_queue;
    Type1 second_queue;
    s32 pool;
    u32 buffer;
} Type2;

/* Sets up the clan member pool (0x1DC-byte records) in the buffer once, when the flag at 0x3D0
   is clear, and splits the pointer array into two empty pages. */
void mp_clan_member_setup(Type2 *clan, u32 base, s32 arg2, s32 capacity)
{
    if (clan->is_set_up == 0) {
        u32 buffer = base;
        s32 size;
        Type1 *first;
        Type1 *second;

        clan->f3D8 = 0;
        clan->capacity = capacity;
        clan->is_set_up = 1;
        size = block_pool_bytes_needed(buffer, capacity * 2, 0x1DC, 4);
        clan->pool = block_pool_create(buffer, size, 0x1DC, 4);
        buffer += size;
        {
            u32 address = buffer;
            u32 alignment = 4;
            u32 remainder = address % alignment;

            if (remainder != 0) {
                address += alignment - remainder;
            }
            buffer = address;
        }
        clan->buffer = buffer;
        libc_memset((void *)buffer, 0, clan->capacity * 8);
        first = &clan->first_queue;
        second = &clan->second_queue;
        first->count = 0;
        first->items = clan->buffer;
        first->f4 = 0;
        second->count = 0;
        second->items = clan->capacity * 4 + clan->buffer;
        second->f4 = 0;
    }
}
