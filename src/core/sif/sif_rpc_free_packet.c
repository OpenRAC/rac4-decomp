/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x10];
    u32 f10;
    u8 pad2[4];
    s32 f18;
} Obj;

/* Marks an RPC packet free. */
void sif_rpc_free_packet(Obj *packet) {
    packet->f18 = 0;
    packet->f10 &= ~1;
}
