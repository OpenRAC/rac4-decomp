/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebAllocator WebAllocator;
struct WebAllocator {
    char _p0[0x1041C];
    void *f1041C;
};

s32 func_0015DB88(void *);
s32 alloc_record_table_reset_count();
extern s32 web_allocator_vtable[];

/* Destructor: restores the object's table pointer, resets its counter and frees it when bit 0 of
   the flags is set. */
void web_allocator_destruct(WebAllocator *object, s32 flags) {
    object->f1041C = web_allocator_vtable;
    alloc_record_table_reset_count();
    if (flags & 1) {
        func_0015DB88(object);
    }
}
