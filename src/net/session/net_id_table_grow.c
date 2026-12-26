/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32*);
extern s32 net_id_table_allocate(s32 arg0, s32 *arg1);

/* Copies a buffer through a scratch allocation, runs a callback on it, and copies it back. */
s32 net_id_table_grow(s32 arg0, s32 *arg1) {
    s32 sp[1];
    s32 n;

    if (arg1 == 0) {
        return 0xDAC2;
    }
    if (dme_heap_calloc(sp, (u32)(arg1[1] * 4)) != 0) {
        return 0xDAC4;
    }
    n = arg1[1] * 4;
    libc_memcpy((u8 *)sp[0], (u8 *)arg1[2], n);
    dme_heap_free(arg1 + 2);
    if (net_id_table_allocate(arg0, arg1) != 0) {
        return 0xDAC4;
    }
    libc_memcpy((u8 *)arg1[2], (u8 *)sp[0], n);
    dme_heap_free(sp);
    return 0;
}
