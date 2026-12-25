/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

void libc_memset(void *, s32, s32);
s32 dme_heap_calloc(void **, s32);
/* Allocates and clears a 12-byte id table header in *arg0. Returns 0, 0xDAC4 when allocation
   fails or 0xDAC5 when *arg0 is already set. */
s32 net_id_table_create(void **out_table) {
    if (*out_table == NULL) {
        if (dme_heap_calloc(out_table, 0xC) != 0) {
            return 0xDAC4;
        }
        libc_memset(*out_table, 0, 0xC);
        return 0;
    }
    return 0xDAC5;
}
