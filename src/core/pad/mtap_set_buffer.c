/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E9D8 (NTSC-U func_0012E9D8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 mtap_rpc_client[];
extern s32 mtap_rpc_buffer[];

/* Sends multitap request 6 with one argument and returns the server's reply, or 0 if the call
   fails. */
s32 mtap_set_buffer(s32 value) {
    s32 result;
    mtap_rpc_buffer[1] = value;
    result = sce_sif_call_rpc(mtap_rpc_client, 6, 0, mtap_rpc_buffer, 0x80, mtap_rpc_buffer, 0x80, 0, 0);
    if (result >= 0) {
        return mtap_rpc_buffer[0];
    }
    return 0;
}
