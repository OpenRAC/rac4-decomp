#include "common.h"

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

extern s32 func_L00_0077D148(s32 base, s32 count, s32 size, s32 alignment);
extern s32 func_L00_0077D0F0(s32 base, s32 length, s32 size, s32 alignment);
extern void *func_0011A518(void *destination, s32 value, u32 length);

static inline u32 align_address(u32 address, u32 alignment)
{
    u32 remainder = address % alignment;
    if (remainder != 0) {
        address += alignment - remainder;
    }
    return address;
}

MenuAllocation *func_L00_00775238__pal(MenuAllocation *object, s32 unused, s32 capacity)
{
    u32 base;
    u32 length;
    u32 alignment = 4;
    MenuSlotArray *first;
    MenuSlotArray *second;

    object->wait_limit = 10000;
    object->field_00[0] = 0;
    object->field_0c[0] = 0;
    object->field_14[0] = 0;
    object->field_1c = -1;
    object->field_20[0] = 0;
    object->field_24 = -1;
    object->field_28 = -1;
    object->capacity = capacity;

    base = align_address((u32)(object + 1), alignment);
    length = func_L00_0077D148(base, capacity * 2, 0x1A4, 4);
    object->buffer = func_L00_0077D0F0(base, length, 0x1A4, 4);
    base += length;
    base = align_address(base, alignment);
    object->slot_memory = (u32 *)base;
    func_0011A518((u32 *)base, 0, object->capacity * 8);

    first = &object->first;
    second = &object->second;
    first->first = 0;
    first->slots = object->slot_memory;
    first->last = 0;
    second->first = 0;
    second->slots = (u32 *)((object->capacity * sizeof(u32)) + (u32)object->slot_memory);
    second->last = 0;
    return object;
}
