/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0013C268. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 sif_rpc_bind(void *, s32, s32);

extern int kprintf();

typedef struct {
    u8 pad[0x24];
    s32 serve;
} PadRpcClient;

extern s32 pad_initialized;
extern s32 pad_debug_messages_enabled;
extern PadRpcClient pad_rpc_client[];
extern char str_libpad_module_version_mismatch[];
extern char pad_version_format[];
extern s32 pad_get_module_version(void);
extern s32 pad_init_module();

/* Binds the two pad RPC servers, waiting until each answers, checks that the pad module has
   major version 4, and initializes it. Returns 0 on a version mismatch. */
s32 func_0013B1D0__pal(s32 mode) {
    s32 i;
    s32 result;

    if (pad_initialized == 0) {
        while (1) {
            sif_rpc_bind(&pad_rpc_client[0], 0x80000100, 0);
            if (pad_rpc_client[0].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        while (1) {
            sif_rpc_bind(&pad_rpc_client[1], 0x80000101, 0);
            if (pad_rpc_client[1].serve != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        result = pad_get_module_version();
        if ((result >> 8) != 4) {
            if (pad_debug_messages_enabled != 0) {
                kprintf(str_libpad_module_version_mismatch);
                kprintf(pad_version_format, 4, 0, result >> 8, result & 0xFF);
            }
            return 0;
        }
    }
    result = pad_init_module(mode);
    pad_initialized = 1;
    return result;
}
