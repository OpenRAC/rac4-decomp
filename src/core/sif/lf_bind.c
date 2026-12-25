/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123D10 (NTSC-U func_00123D10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[4];
} Type1;

extern s32 D_00164740[];
extern u8 loadfile_rpc_client[];
extern u8 D_001A9728[];
extern u8 loadfile_rpc_buffer[];
extern s32 func_0012A538(void *, u32, s32);
extern s32 sce_sif_call_rpc();

/* Binds the IOP module loader RPC client (server 0x80000006) once, then reads and stores the
   server's 4-byte version. Returns 0, -1 if the bind fails or -0x10001 if the version call
   fails. */
s32 lf_bind(void)
{
    s32 i;

    if (D_00164740[0] < 0) {
        for (;;) {
            if (func_0012A538(loadfile_rpc_client, 0x80000006, 0) < 0) {
                return -1;
            }
            if (*(s32 *)(loadfile_rpc_client + 0x24) != 0) {
                D_00164740[0] = 0;
                if (sce_sif_call_rpc(loadfile_rpc_client, 0xFF, 0, 0, 0, loadfile_rpc_buffer, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                *(Type1 *)D_001A9728 = *(Type1 *)loadfile_rpc_buffer;
                return 0;
            }
            i = 0x100000;
            while (--i != -1) {
            }
        }
    }
    return 0;
}
