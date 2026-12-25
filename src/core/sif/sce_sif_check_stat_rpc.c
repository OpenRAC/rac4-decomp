/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122A10 (NTSC-U func_00122A10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[4]; s32 x18; } Type1;
typedef struct { Type1 *x0; s32 x4; } Type2;
/* Returns 1 while an RPC request is still outstanding: its packet is in use and still carries
   the same sequence number. */
s32 sce_sif_check_stat_rpc(Type2 *client) {
    Type1 *packet = client->x0;
    if (packet == 0 || client->x4 != packet->x18 || !(packet->x10 & 1)) {
        return 0;
    }
    return 1;
}
