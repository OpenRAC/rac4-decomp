/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 kind;
    u8 pad04[0x40];
    u32 count;
} PacketHashKey;

extern s32 func_0011A2DC(const void *first, const void *second, u32 count);

s32 func_L00_00528B30(s32 left, s32 right)
{
    const PacketHashKey *first = (const PacketHashKey *)left;
    const PacketHashKey *second = (const PacketHashKey *)right;

    if (first->kind != second->kind || first->count != second->count) {
        return 1;
    }
    return func_0011A2DC(first + 1, second + 1, first->count);
}
