/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012FCE8 (NTSC-U func_0012FCE8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 pad_rpc_buffer[];
extern u8 pad_rpc_client[];
/* Asks the pad module for its version (request 0x12). Returns 0 if the call fails. */
s32 pad_get_module_version(void) {
    s32 result;
    pad_rpc_buffer[0] = 0x12;
    result = sce_sif_call_rpc(pad_rpc_client, 1, 0, pad_rpc_buffer, 0x80, pad_rpc_buffer, 0x80, 0, 0);
    if (result < 0) {
        return 0;
    }
    return pad_rpc_buffer[3];
}
