/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123ED8 (NTSC-U func_00123ED8, commit 403f30a9) */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 module_address;
    s32 args_size;
    char f8[0xFC];
    char args[0xFC];
} LoadModuleRequest;

typedef struct {
    char f0[0xFC];
} ModuleArgumentBlock;

extern LoadModuleRequest loadfile_rpc_buffer;
extern u8 loadfile_rpc_client[];
extern s32 lf_bind(void);
extern s32 lf_version_mismatch(void);
extern s32 sce_sif_call_rpc();
extern void libc_memcpy(void *, void *, s32);

/* Submits the bounded request payload and returns its status and size. */
s32 _sceSifLoadModuleBuffer(s32 arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    if (lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (lf_version_mismatch() != 0) {
        return 0xFFFEFFFC;
    }
    loadfile_rpc_buffer.module_address = arg0;
    if (arg2 != 0) {
        if (arg1 > 0xFC) {
            *(ModuleArgumentBlock *)loadfile_rpc_buffer.args = *(ModuleArgumentBlock *)arg2;
            loadfile_rpc_buffer.args_size = 0xFC;
        } else {
            libc_memcpy(loadfile_rpc_buffer.args, (void *)arg2, arg1);
            loadfile_rpc_buffer.args_size = arg1;
        }
    } else {
        loadfile_rpc_buffer.args_size = 0;
    }
    if (sce_sif_call_rpc(loadfile_rpc_client, 6, 0, &loadfile_rpc_buffer, 0x200, &loadfile_rpc_buffer, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    {
        s32 var1 = loadfile_rpc_buffer.module_address;
        *arg3 = loadfile_rpc_buffer.args_size;
        return var1;
    }
}
