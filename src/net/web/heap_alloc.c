/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"


typedef struct WebHeap WebHeap;

typedef struct {
    u8 pad0[0xC];
    s32 (*allocate)(WebHeap *, u16 *, u32);
} WebHeapVtable;

struct WebHeap {
    u8 pad0[0x10414];
    s32 allocation_count;
    u8 pad10418[4];
    WebHeapVtable *vtable;
};

extern char str_cmemory_context_base_cpp[];
extern void assert_fail(char *, s32);

/* Allocates from a heap with the given alignment through its allocate method, adding padding to
   the size (at least 8 bytes), and counts the allocation. */
s32 heap_alloc(WebHeap *heap, u16 *size, u32 alignment) {
    s32 padding = 4;
    s32 block;

    if (alignment >= 0x100) {
        assert_fail(str_cmemory_context_base_cpp, 0x52);
    }
    if (alignment != 0) {
        if (alignment >= 5) {
            padding = alignment;
        }
    }
    block = heap->vtable->allocate(heap, size + padding, alignment);
    heap->allocation_count++;
    return block;
}
