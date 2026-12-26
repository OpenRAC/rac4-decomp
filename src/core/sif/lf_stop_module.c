/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123ED8 (NTSC-U func_00123ED8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 args_size;
    char f8[0xFC];
    char args[0xFC];
} LoadModuleRequest;

typedef struct {
    char f0[0xFC];
} ModuleArgumentBlock;

extern LoadModuleRequest loadfile_rpc_buffer;
extern u8 loadfile_rpc_client[];
extern s32 lf_bind();
extern s32 lf_version_mismatch();
extern s32 sce_sif_call_rpc();
extern void libc_memcpy(void *, void *, s32);

/* Same as `_sceSifLoadModuleBuffer` but calls module loader function 7: sends a word and up to 0xFC argument
   bytes, returns the reply word and stores the second reply word through the last parameter. */
s32 lf_stop_module(s32 arg0, s32 args_size, s32 args, s32 *module_result)
{
    if (lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (lf_version_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    loadfile_rpc_buffer.f0 = arg0;
    if (args != 0) {
        if (args_size > 0xFC) {
            *(ModuleArgumentBlock *)loadfile_rpc_buffer.args = *(ModuleArgumentBlock *)args;
            loadfile_rpc_buffer.args_size = 0xFC;
        } else {
            libc_memcpy(loadfile_rpc_buffer.args, (void *)args, args_size);
            loadfile_rpc_buffer.args_size = args_size;
        }
    } else {
        loadfile_rpc_buffer.args_size = 0;
    }
    if (sce_sif_call_rpc(loadfile_rpc_client, 7, 0, &loadfile_rpc_buffer, 0x200, &loadfile_rpc_buffer, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 result = loadfile_rpc_buffer.f0;
        *module_result = loadfile_rpc_buffer.args_size;
        return result;
    }
}
