/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls  */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10404];
    s32 f10408;
    s32 f1040C;
    s32 f10410;
    s32 f10414;
    s32 f10418;
    s32 *f1041C;
} WebAllocator;

extern s32 web_allocator_vtable[];
extern s32 alloc_record_table_init(WebAllocator *);

/* Sets an allocator up: its method table, empty counters and a cleared block table. Returns what clearing the table gives. */
s32 web_allocator_construct(WebAllocator *allocator) {
    allocator->f1040C = 0;
    allocator->f0 = 0;
    allocator->f10410 = 0;
    allocator->f10414 = 0;
    allocator->f10418 = 0;
    allocator->f10408 = 0;
    allocator->f1041C = web_allocator_vtable;
    return alloc_record_table_init(allocator);
}
