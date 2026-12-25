/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012DCA0 (NTSC-U func_0012DCA0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 f24;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x14 - 0xC];
    char f14[0x400];
} Type2;

extern Type1 mc_rpc_client;
extern Type2 mc_open_request;
extern u8 D_001AEE40[];
extern s32 mc_semaphore;
extern s32 D_00167BF8[];
extern s32 func_00126BF0(s32);
extern s32 func_00126BC0(s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 sce_sif_call_rpc();
extern void mc_rpc_end_callback();

/* Starts an asynchronous open of a file on a memory card with the given port, slot, path and
   mode. Returns 0, or a negative error if the library is not ready, busy or the path is empty. */
s32 func_0013A160(s32 port, s32 slot, char *path, s32 mode)
{
    if (mc_rpc_client.f24 == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore) < 0) {
        return -200;
    }
    if (path == 0 || *path == 0) {
        func_00126BC0(mc_semaphore);
        return -210;
    }
    libc_strncpy(mc_open_request.f14, path, 0x3FF);
    mc_open_request.f0 = port;
    mc_open_request.f8 = mode;
    mc_open_request.f4 = slot;
    mc_open_request.f14[0x3FF] = 0;
    if (sce_sif_call_rpc(&mc_rpc_client, 2, 1, &mc_open_request, 0x414, D_001AEE40, 4, mc_rpc_end_callback, 0) != 0) {
        func_00126BC0(mc_semaphore);
        return -91;
    }
    D_00167BF8[0] = 2;
    return 0;
}
