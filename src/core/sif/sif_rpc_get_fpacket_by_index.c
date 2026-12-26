/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x1C];
    u8 *base;
    s32 count;
} Tab;

extern s32 sif_rpc_get_fpacket(u8 *arg0);

/* Returns the reply packet with the given index, falling back to the next one in rotation when
   the index is out of range. */
u8 *sif_rpc_get_fpacket_by_index(Tab *pool, s32 index) {
    if (index < 0 || index >= pool->count) {
        return (u8 *)sif_rpc_get_fpacket((u8 *)pool);
    }
    return pool->base + (index << 6);
}
