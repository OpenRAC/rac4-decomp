#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern s32 block_pool_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 block_pool_bytes_needed(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 f0;
    s32 f4;
    u32 f8;
} Type1;

typedef struct {
    u8 pad0[0x3D0];
    u8 f3D0;
    u8 pad3D1[7];
    u8 f3D8;
    u8 pad3D9[0xB];
    s32 f3E4;
    Type1 f3E8;
    Type1 f3F4;
    s32 f400;
    u32 f404;
} Type2;

/* Sets up the clan member pool (0x1DC-byte records) in the buffer once, when the flag at 0x3D0
   is clear, and splits the pointer array into two empty pages. */
void func_L00_007670A0(Type2 *clan, u32 base, s32 arg2, s32 capacity)
{
    if (clan->f3D0 == 0) {
        u32 buffer = base;
        s32 size;
        Type1 *first;
        Type1 *second;

        clan->f3D8 = 0;
        clan->f3E4 = capacity;
        clan->f3D0 = 1;
        size = block_pool_bytes_needed(buffer, capacity * 2, 0x1DC, 4);
        clan->f400 = block_pool_create(buffer, size, 0x1DC, 4);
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
        clan->f404 = buffer;
        libc_memset((void *)buffer, 0, clan->f3E4 * 8);
        first = &clan->f3E8;
        second = &clan->f3F4;
        first->f0 = 0;
        first->f8 = clan->f404;
        first->f4 = 0;
        second->f0 = 0;
        second->f8 = clan->f3E4 * 4 + clan->f404;
        second->f4 = 0;
    }
}
