#include "common.h"
#include "names/net.h"

extern void dme_heap_free(void *);

// Release the four pointer fields at +0x10, +0x1C, +0x14 and +0x18 through
// `dme_heap_free` (each only when set), then release the owner itself. The
// stack copy of the pointer is what gives the final call its address argument.
void rt_free_key_entry(void *owner) {
    s32 self_ref = (s32)owner;
    if (owner != NULL) {
        if (*(s32 *)((u8 *)owner + 0x10) != 0) {
            dme_heap_free((u8 *)owner + 0x10);
        }
        if (*(s32 *)((u8 *)owner + 0x1C) != 0) {
            dme_heap_free((u8 *)owner + 0x1C);
        }
        if (*(s32 *)((u8 *)owner + 0x14) != 0) {
            dme_heap_free((u8 *)owner + 0x14);
        }
        if (*(s32 *)((u8 *)owner + 0x18) != 0) {
            dme_heap_free((u8 *)owner + 0x18);
        }
        dme_heap_free(&self_ref);
    }
}
