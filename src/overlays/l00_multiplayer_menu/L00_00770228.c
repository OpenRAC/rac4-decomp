#include "common.h"

extern void *func_0011A518(void *, s32, u32);
extern s32 func_L00_0077D0F0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0077D148(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
} Type1;

typedef struct {
    char f0[12];
    char fC[8];
    char f14[4];
    s32 f18;
    s32 f1C;
    char f20[4];
    s32 f24;
    s32 f28;
    s32 f2C;
    Type1 f30;
    Type1 f3C;
    s32 f48;
    u32 *f4C;
} Type2;

static inline u32 align_address(u32 address, u32 alignment)
{
    u32 remainder = address % alignment;
    if (remainder != 0) {
        address += alignment - remainder;
    }
    return address;
}

/* Initializes the object and its two lists in aligned storage. */
Type2 *func_L00_00770228(Type2 *object, s32 unused, s32 capacity)
{
    u32 base;
    u32 length;
    u32 alignment = 4;
    Type1 *first;
    Type1 *second;

    object->f18 = 10000;
    object->f0[0] = 0;
    object->fC[0] = 0;
    object->f14[0] = 0;
    object->f1C = -1;
    object->f20[0] = 0;
    object->f24 = -1;
    object->f28 = -1;
    object->f2C = capacity;

    base = align_address((u32)(object + 1), alignment);
    length = func_L00_0077D148(base, capacity * 2, 0x1A4, 4);
    object->f48 = func_L00_0077D0F0(base, length, 0x1A4, 4);
    base += length;
    base = align_address(base, alignment);
    object->f4C = (u32 *)base;
    func_0011A518((u32 *)base, 0, object->f2C * 8);

    first = &object->f30;
    second = &object->f3C;
    first->f0 = 0;
    first->f8 = object->f4C;
    first->f4 = 0;
    second->f0 = 0;
    second->f8 = (u32 *)((object->f2C * sizeof(u32)) + (u32)object->f4C);
    second->f4 = 0;
    return object;
}
