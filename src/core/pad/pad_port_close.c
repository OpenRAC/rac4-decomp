/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} Ent;
extern s32 sce_sif_call_rpc();
extern u8 pad_rpc_client_short[];
extern Ent pad_port_states_short[][4];
extern s32 pad_rpc_buffer_short[];

/* Sends request 0xE for a port/slot if its entry is open and returns the reply word. */
s32 pad_port_close(s32 port, s32 slot)
{
    if (pad_port_states_short[port][slot].open == 0)
        return 0;
    pad_rpc_buffer_short[0] = 14;
    pad_rpc_buffer_short[1] = port;
    pad_rpc_buffer_short[2] = slot;
    pad_rpc_buffer_short[4] = 1;
    if (sce_sif_call_rpc(pad_rpc_client_short, 1, 0, pad_rpc_buffer_short, 128, pad_rpc_buffer_short, 128, 0, 0) < 0)
        return 0;
    pad_port_states_short[port][slot].open = 0;
    return pad_rpc_buffer_short[3];
}
