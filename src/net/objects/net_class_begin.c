/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xF8]; u32 fF8; s32 fFC; char _p100[0x10]; u32 f110; } Ctx;
extern Ctx *net_object_context;
extern s32 net_class_field_count;
extern char net_class_field_indices[];
s32 dme_heap_calloc(char *, u64);
s32 dme_map_transport_error(s32);
/* Starts a new object class: clears the pending field count and allocates its field index list.
   Returns 8 when the class table is full. */
s32 net_class_begin(void) {
    Ctx *c = net_object_context;
    if (c->f110 >= c->fF8) {
        return 8;
    }
    net_class_field_count = 0;
    return dme_map_transport_error(dme_heap_calloc(net_class_field_indices, (u32)(c->fFC * 4)));
}
