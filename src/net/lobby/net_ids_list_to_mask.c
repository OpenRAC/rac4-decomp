/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void libc_qsort(void *a, u32 n, u32 es, void *cmp);
extern u32 net_ids_to_mask(s32 arg0, u16 *arg1, u16 arg2);
extern s32 net_compare_u16(u16 *, u16 *);

/* Collects arg1 and the zero-terminated u16 varargs into a table, sorts it and passes it on. */
void net_ids_list_to_mask(s32 arg0, u16 arg1, ...) {
    u16 ids[0x21];
    u16 count;
    u64 *ap;
    u64 *p;

    count = 1;
    libc_memset(ids, 0, 0x42);
    ap = (u64 *)((char *)__builtin_next_arg(arg1) - 48);
    ids[0] = arg1;
    if ((ids[1] = *(u16 *)ap++) != 0) {
        do {
            count++;
            if (count >= 0x20) {
                break;
            }
            p = ap;
            ap++;
        } while ((ids[count] = *(u16 *)p) != 0);
    }
    libc_qsort(ids, count, 2, net_compare_u16);
    net_ids_to_mask(arg0, ids, count);
}
