/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E400 (NTSC-U func_0012E400, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 f24;
} McRpcClient;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *f1C;
} McRequest;

extern McRpcClient mc_rpc_client;
extern McRequest D_001AD900;
extern u8 D_001ADD80[];
extern u8 D_001AEE40[];
extern s32 *D_001AD8A8;
extern s32 *D_001AD8AC;
extern s32 *D_001AD8B0;
extern s32 mc_semaphore;
extern s32 D_00167BF8[];
extern s32 func_00126BF0(s32);
extern s32 func_00126BC0(s32);
extern void func_00129CE0(void *, s32);
extern s32 sce_sif_call_rpc();
extern void mc_get_info_complete();

/* Sends memory card request 1 (get info) for a port and slot; each non-null output pointer asks
   for that value. Returns 0 once the request is sent, -100 if the server is not bound, -200 if
   another request holds the semaphore and -91 if the call fails. */
s32 mc_get_info(s32 port, s32 slot, s32 *type_out, s32 *free_out, s32 *format_out)
{
    if (mc_rpc_client.f24 == 0) {
        return -100;
    }
    if (func_00126BF0(mc_semaphore) < 0) {
        return -200;
    }
    D_001AD900.f4 = port;
    D_001AD900.f8 = slot;
    D_001AD900.f1C = D_001ADD80;
    if (type_out != 0) {
        D_001AD900.f14 = 1;
    } else {
        D_001AD900.f14 = 0;
    }
    if (free_out != 0) {
        D_001AD900.f10 = 1;
    } else {
        D_001AD900.f10 = 0;
    }
    if (format_out != 0) {
        D_001AD900.fC = 1;
    } else {
        D_001AD900.fC = 0;
    }
    D_001AD8A8 = type_out;
    D_001AD8AC = free_out;
    D_001AD8B0 = format_out;
    func_00129CE0(D_001ADD80, 0xC0);
    if (sce_sif_call_rpc(&mc_rpc_client, 1, 1, &D_001AD900, 0x30, D_001AEE40, 4, mc_get_info_complete, D_001ADD80) != 0) {
        func_00126BC0(mc_semaphore);
        return -91;
    }
    D_00167BF8[0] = 1;
    return 0;
}
