/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 loadfile_rpc_buffer[];
extern u8 loadfile_rpc_client[];
extern s32 lf_bind(void);
extern s32 lf_version_mismatch(void);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

/* Calls module loader function 8 with one word and returns the reply word, or a negative error
   if binding, the version check or the call fails. */
s32 lf_unload_module(s32 value)
{
    if (lf_bind() < 0) {
        return (s32)0xFFFF0000u;
    }
    if (lf_version_mismatch()) {
        return (s32)0xFFFEFFFCu;
    }
    loadfile_rpc_buffer[0] = value;
    if (sce_sif_call_rpc(loadfile_rpc_client, 8, 0, loadfile_rpc_buffer, 4,
                      loadfile_rpc_buffer, 4, 0, 0) < 0) {
        return (s32)0xFFFEFFFFu;
    }
    return loadfile_rpc_buffer[0];
}
