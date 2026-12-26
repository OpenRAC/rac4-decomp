/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012EC28 (NTSC-U func_0012EC28, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 mtap_rpc_client[];
extern s32 mtap_rpc_buffer[];
extern u8 str_sce_mtap_get_mod_version_rpc[];
extern void debug_print_stub();

/* Asks the multitap module for its version (request 5). Returns 0 if the call fails. */
s32 mtap_get_module_version(void) {
    s32 result;
    result = sce_sif_call_rpc(mtap_rpc_client, 5, 0, mtap_rpc_buffer, 0x80, mtap_rpc_buffer, 0x80, 0, 0);
    if (result < 0) {
        debug_print_stub(str_sce_mtap_get_mod_version_rpc);
        return 0;
    }
    return mtap_rpc_buffer[0];
}
