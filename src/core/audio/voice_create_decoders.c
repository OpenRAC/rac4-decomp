/* cflags: -O2 -G8 -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Object {
    u64 magic;
    u8 unknown8[0x10];
    u8 type;
    u8 unknown19[3];
    void *data;
    u8 unknown20[0x10];
    void *buffer30;
    void *buffer34;
} Object;

extern void *(*voice_alloc[])(u32 count, u32 bytes);
extern u16 voice_instance_count[];
extern s32 voice_vu_mode[];
extern s32 voice_create_synths(void **data0, void **data1, void **data2);
extern s32 voice_destroy_decoders(Object **object0, Object **object1, Object **object2);

/* Allocates three decoder handles for the three-way mixer and their synthesis states; returns 0
   or an error code. */
s32 voice_create_decoders(Object **first_out, Object **second_out, Object **third_out)
{
    Object *first;
    Object *second;
    Object *third;

    if (first_out == 0 || second_out == 0 || third_out == 0) {
        return 0x181A;
    }
    *first_out = 0;
    *second_out = 0;
    *third_out = 0;

    first = voice_alloc[0](1, 0x38);
    if (first == 0) {
        return 0x1770;
    }
    *first_out = first;
    first->type = 0xB;
    first->magic = 0xFACE;

    second = voice_alloc[0](1, 0x38);
    if (second == 0) {
        return 0x1770;
    }
    *second_out = second;
    second->type = 0xB;
    second->magic = 0xFACE;

    third = voice_alloc[0](1, 0x38);
    if (third == 0) {
        return 0x1770;
    }
    *third_out = third;
    third->type = 0xB;
    third->magic = 0xFACE;

    if (voice_vu_mode[0] == 3) {
        first->buffer30 = voice_alloc[0](0x1000, 1);
        if (first->buffer30 == 0)
            return 0x1770;
        first->buffer34 = voice_alloc[0](0x1000, 1);
        if (first->buffer34 == 0)
            return 0x1770;
        second->buffer30 = voice_alloc[0](0x1000, 1);
        if (second->buffer30 == 0)
            return 0x1770;
        second->buffer34 = voice_alloc[0](0x1000, 1);
        if (second->buffer34 == 0)
            return 0x1770;
        third->buffer30 = voice_alloc[0](0x1000, 1);
        if (third->buffer30 == 0)
            return 0x1770;
        third->buffer34 = voice_alloc[0](0x1000, 1);
        if (third->buffer34 == 0)
            return 0x1770;
    }

    if (voice_create_synths(&first->data, &second->data, &third->data) != 0) {
        voice_destroy_decoders(first_out, second_out, third_out);
        return 0x1770;
    }
    voice_instance_count[0]++;
    return 0;
}
