/* cflags: -O0 -fno-opt-stack */
#include "common.h"
#include "names/loader.h"

/* What the packed game image holds: records of a header and SIZE bytes. */
typedef struct {
    u32 *dst;
    u32 size;
    u32 type;
    u32 entry;
} ImageRecord;

extern u8 loader_unpack_buffer[];
extern u8 loader_packed_image[];
extern s32 loader_unpack(void *, void *);
extern void func_008026F0(void);

/* Unpacks the game image and copies each record to its address, 8 bytes at a time where all is aligned. Stops at
 * the first record with another entry point and returns the entry point. The two returns at the end are never
 * reached, but the disc has their branches: this file was compiled without optimisation. */
u32 loader_load_payload(void) {
    u8 *next;
    u32 entry;
    u32 *src;
    u32 *dst;
    ImageRecord *record;
    s64 *src8;
    s64 *dst8;
    u32 *end;

    next = loader_unpack_buffer;
    entry = 0;
    loader_unpack(loader_packed_image, next);
    while (1) {
        record = (ImageRecord *)next;
        next += 0x10;
        src = (u32 *)next;
        dst = record->dst;
        if (entry == 0) {
            entry = record->entry;
        } else if (entry != record->entry) {
            break;
        }
        if ((record->size & 7) == 0 && ((u32)src & 7) == 0 && ((u32)dst & 7) == 0) {
            src8 = (s64 *)src;
            dst8 = (s64 *)dst;
            end = (u32 *)((u8 *)dst + record->size);
            while ((u32 *)dst8 != end) {
                *dst8 = *src8;
                src8++;
                dst8++;
            }
        } else {
            end = (u32 *)((u8 *)dst + record->size);
            while (dst <= end) {
                *dst = *src;
                src++;
                dst++;
            }
        }
        next += record->size;
    }
    return entry;
    return;
    return;
}

/* The start code's main(): the constructors, then the same as the entry does. Nothing calls it. */
s32 loader_main(void) {
    func_008026F0();
    loader_load_payload();
    return 0;
}
