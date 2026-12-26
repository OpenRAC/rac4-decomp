/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; } Obj;
typedef struct { s32 w[7]; } Buf;
extern s32 dme_buffer_calloc(Obj *, s32, s32);
extern void *libc_memset(void *, s32, u32);
extern void flush_cache(s32);
extern void sif_rpc_get_other_data(Buf *, s32, s32, s32, s32);
/* Allocates a 64-byte-aligned buffer and fills it with b bytes from address a through
   `sif_rpc_get_other_data`, probably reading IOP memory. Returns 100 when the allocation fails. */
s32 net_read_iop_memory(s32 source, s32 size, Obj *buffer_info) {
    Buf buf;
    if (buffer_info == 0) {
        return 2;
    }
    if (dme_buffer_calloc(buffer_info, size, 0x40) != 0) {
        return 100;
    }
    if (buffer_info->f4 == 0) {
        return 100;
    }
    libc_memset(&buf, 0, sizeof(Buf));
    flush_cache(0);
    sif_rpc_get_other_data(&buf, source, buffer_info->f4, size, 0);
    flush_cache(0);
    return 0;
}
