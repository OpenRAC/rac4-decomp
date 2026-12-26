/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Walks the 0x34-byte records at `dme_assemblies_short` (256 of them), releasing each one whose word at +0x30 is set; then releases `dme_assemblies_short` and the four globals `dme_next_handler_ids`, `dme_receive_handlers`, `dme_dispatch_buffer`, `dme_receive_counts` that are set, and clears `dme_dispatch_ready`. */
extern s32 dme_heap_free(s32 *);
extern u8 *dme_assemblies_short[];
extern s32 dme_dispatch_buffer[];
extern s32 dme_receive_handlers[];
extern s32 dme_next_handler_ids[];
extern s32 dme_receive_counts[];
extern s8 dme_dispatch_ready[];

/* Releases all reassembly buffers and the dispatcher tables and marks the dispatcher destroyed.
   Returns 0. */
s32 dme_dispatch_destroy(void) {
    u8 *entry;
    s32 offset;
    u32 i;

    if (dme_assemblies_short[0] != NULL) {
        i = 0;
        offset = 0;
        do {
            entry = (u8 *)((u32)offset + (u32)dme_assemblies_short[0]);
            offset += 0x34;
            if (*(s32 *)(entry + 0x30) != 0) {
                dme_heap_free((s32 *)(entry + 0x30));
            }
            i += 1;
        } while (i < 0x100U);
        dme_heap_free((s32 *)dme_assemblies_short);
    }
    if (dme_next_handler_ids[0] != 0) {
        dme_heap_free(dme_next_handler_ids);
    }
    if (dme_receive_handlers[0] != 0) {
        dme_heap_free(dme_receive_handlers);
    }
    if (dme_dispatch_buffer[0] != 0) {
        dme_heap_free(dme_dispatch_buffer);
    }
    if (dme_receive_counts[0] != 0) {
        dme_heap_free(dme_receive_counts);
    }
    dme_dispatch_ready[0] = 0;
    return 0;
}
