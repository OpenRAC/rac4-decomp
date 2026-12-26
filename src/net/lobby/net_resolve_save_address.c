/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 w[12]; } Info;
extern u8 net_resolve_saved_address[];
extern void *libc_memcpy(void *, const void *, u32);
/* Copies the 48-byte block at source into `net_resolve_saved_address`. */
void net_resolve_save_address(Info *source) {
    Info t = *source;
    libc_memcpy(net_resolve_saved_address, &t, sizeof(t));
}
