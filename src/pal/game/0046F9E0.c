#include "common.h"

typedef struct { u16 value, pad; } Entry;
typedef struct { u8 pad[32]; Entry items[1]; } Table;
extern void *func_0046EFE0(void *object);

s32 func_0046F9E0(u8 *object, s32 sourceAddress, s32 tag, s32 duration, f32 sample, s32 byte1, s32 byte2)
{
    u8 **slot;
    u8 *node;
    u8 *current;
    u16 halfword;

    node = func_0046EFE0(object);
    if (node != NULL) {
        *(u8 *)(node + 0x16) = byte1;
        *(u8 *)(node + 0x17) = byte2;
        *(u8 *)(node + 0x14) = tag;
        *(s32 *)(node + 0) = sourceAddress;
        *(f32 *)(node + 4) = sample;
        *(u8 *)(node + 0x15) = 0;
        halfword = ((Table *)sourceAddress)->items[(s32)sample].value;
        *(f32 *)(node + 8) = 1.0f;
        *(u16 *)(node + 0xC) = halfword;
        *(f32 *)(node + 0x1C) = 0.0f;
        if (duration > 0) {
            *(f32 *)(node + 0x1C) = -1.0f / (f32)duration;
        }
        *(f32 *)(node + 0x18) = -*(f32 *)(node + 0x1C);
        slot = (u8 **)((u8 *)object + 0x50);
        if (*(u8 **)((u8 *)object + 0x50) != NULL) {
            do {
                current = *slot;
                slot = (u8 **)(current + 0x10);
            } while (*(u8 **)(current + 0x10) != NULL);
        }
        *slot = node;
        *(u8 **)(node + 0x10) = NULL;
    }
    return (s32)node;
}
